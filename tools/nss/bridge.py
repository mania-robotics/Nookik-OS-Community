# SPDX-License-Identifier: MPL-2.0
"""Optional ROS 2 client. ROS imports are deferred until the host connects."""

from nss import ops, resolve, validate


class Bridge:
    def __init__(self, node, owner_policy):
        from communication_skills.action import Say
        from interaction_skills.msg import SetExpression
        from rclpy.action import ActionClient

        self.policy = owner_policy
        self.say = ActionClient(node, Say, "/skill/say")
        self.expression = node.create_publisher(SetExpression, "/skill/set_expression", 1)
        self.goal = Say.Goal
        self.message = SetExpression

    def send(self, manifest, trigger, op, value, feedback=None):
        # Host policy checks the exact approved manifest, not just its self-asserted ID.
        m = validate(manifest)
        if op not in ("say", "set_expression") or op not in m.get("interfaces", []):
            raise PermissionError(op)
        caps, grants = self.policy(m)
        cap = "speech" if op == "say" else "emotions"
        if (
            cap not in caps
            or cap not in m["requires"] + m["optional"]
            or ops[op] not in grants
            or not resolve(m, caps, grants, trigger)["ready"]
        ):
            raise PermissionError(op)
        if not isinstance(value, str):
            raise ValueError("text")
        if op == "say":
            if (
                not value.strip()
                or len(value) > 240
                or not value.isprintable()
                or any(c in value for c in "<>&[]{}")
            ):
                raise ValueError("plain text only")
            if not self.say.server_is_ready():
                raise RuntimeError("action unavailable")
            goal = self.goal()
            goal.input = value
            return self.say.send_goal_async(goal, feedback_callback=feedback)
        if value not in ("happy", "sad", "surprised", "angry"):
            raise ValueError("expression")
        msg = self.message()
        msg.expression.expression = value
        self.expression.publish(msg)
        return None
