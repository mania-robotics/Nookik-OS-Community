# SPDX-License-Identifier: MPL-2.0
"""ROS 2 reference acceptance test. Discovery only until --speak is supplied."""

import argparse

from bridge import Bridge
from nss import DOC, load, validate


def reference():
    m = load(DOC / "greeting-card/skill.json")
    m.update(
        id="org.example.reference",
        requires=["speech"],
        permissions=["audio.speak"],
        interfaces=["say"],
        safety="host-mediated",
    )
    return validate(m)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--speak", action="store_true")
    parser.add_argument("--check", action="store_true")
    args = parser.parse_args()
    m = reference()
    if args.check:
        print("Reference manifest OK. No ROS operation.")
        return
    try:
        import rclpy
        from rclpy.node import Node
    except ImportError as e:
        raise SystemExit("Source ROS 2 and the ROS4HRI skills workspace first") from e
    rclpy.init(args=[])
    node = Node("nookik_studio_reference")

    def wait(future, seconds):
        rclpy.spin_until_future_complete(node, future, timeout_sec=seconds)
        if not future.done():
            raise TimeoutError("ROS response overdue")
        return future.result()

    try:

        def policy(request):
            return ({"speech"}, {"audio.speak"}) if args.speak and request == m else (set(), set())

        bridge = Bridge(node, policy)
        if not bridge.say.wait_for_server(timeout_sec=6):
            raise SystemExit("No /skill/say action server")
        print(
            "Say action discovered. Expression subscribers:",
            bridge.expression.get_subscription_count(),
        )
        if args.speak:
            handle = wait(
                bridge.send(m, "touch", "say", "Hello from Nookik", lambda _: print("Feedback")), 5
            )
            if not handle.accepted:
                raise SystemExit("Goal rejected")
            try:
                result = wait(handle.get_result_async(), 15)
            except TimeoutError:
                wait(handle.cancel_goal_async(), 3)
                raise
            if result.status != 4:
                raise SystemExit(f"ROS status {result.status}")
            print("Say succeeded")
    finally:
        node.destroy_node()
        rclpy.shutdown()


if __name__ == "__main__":
    main()
