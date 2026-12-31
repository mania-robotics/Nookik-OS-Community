# SPDX-License-Identifier: MPL-2.0
"""Exercise the CLI and bridge with test doubles, without a DDS participant."""

import sys
import unittest
from types import SimpleNamespace as NS
from unittest.mock import Mock, patch

import reference111


class Reference(unittest.TestCase):
    def run_case(self, mode):
        node = Mock()
        node.create_publisher.return_value.get_subscription_count.return_value = 1
        ros = Mock()
        client = Mock()
        client.wait_for_server.return_value = mode != "absent"
        handle = Mock()
        handle.accepted = mode != "denied"
        future = client.send_goal_async.return_value
        future.result.return_value = handle
        result = handle.get_result_async.return_value
        result.done.return_value = mode != "timeout"
        result.result.return_value = NS(status=6 if mode == "abort" else 4)
        modules = {
            "rclpy": ros,
            "rclpy.node": NS(Node=lambda _: node),
            "rclpy.action": NS(ActionClient=lambda *_: client),
            "communication_skills.action": NS(Say=NS(Goal=NS)),
            "interaction_skills.msg": NS(SetExpression=NS),
        }
        args = ["reference111.py"] + ([] if mode == "discover" else ["--speak"])
        with patch.dict(sys.modules, modules), patch.object(sys, "argv", args):
            if mode in ("absent", "denied", "abort"):
                with self.assertRaises(SystemExit):
                    reference111.main()
            elif mode == "timeout":
                with self.assertRaises(TimeoutError):
                    reference111.main()
                handle.cancel_goal_async.assert_called_once()
            else:
                reference111.main()
        node.destroy_node.assert_called_once()
        ros.shutdown.assert_called_once()
        if mode in ("discover", "absent"):
            client.send_goal_async.assert_not_called()
        else:
            self.assertEqual(client.send_goal_async.call_args.args[0].input, "Hello from Nookik")

    def test_reference(self):
        for mode in ("discover", "absent", "denied", "abort", "timeout", "success"):
            with self.subTest(mode=mode):
                self.run_case(mode)


if __name__ == "__main__":
    unittest.main()
