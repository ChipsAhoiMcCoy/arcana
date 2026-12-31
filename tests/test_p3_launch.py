"""Exercise the launch guard without starting a game or touching real session files."""
from pathlib import Path
from tempfile import TemporaryDirectory
import unittest
from unittest.mock import patch

from tools import p3


class LaunchSessions(unittest.TestCase):
    def setUp(self):
        folder = TemporaryDirectory()
        self.addCleanup(folder.cleanup)
        self.root = Path(folder.name)
        (self.root / "build").mkdir()
        self.running = []
        env = patch.multiple(p3, ROOT=folder.name, LOG=str(self.root / "arcana.8796.log"),
                             all_pids=lambda: self.running)
        env.start()
        self.addCleanup(env.stop)

    def session(self, port, pid, mode):
        self.running.append(pid)
        (self.root / "build" / f"instance-{port}.pid").write_text(str(pid))
        log = "arcana.log" if port == p3.DEFAULT_PORT else f"arcana.{port}.log"
        (self.root / log).write_text(f"arcana log pid={pid} mode={mode}\n")

    def test_player_on_another_port_blocks_dev_launch(self):
        self.session(8793, 100, "play")
        self.session(8794, 200, "dev")
        with self.assertRaises(SystemExit):
            p3.check_launch_sessions(dev=True)

    def test_only_identified_dev_games_can_share(self):
        p3.check_launch_sessions(dev=False)
        self.session(8793, 100, "dev")
        self.session(8794, 200, "dev")
        p3.check_launch_sessions(dev=True)
        with self.assertRaises(SystemExit):
            p3.check_launch_sessions(dev=False)
        (self.root / "arcana.8794.log").write_text("arcana log pid=201 mode=dev\n")
        with self.assertRaises(SystemExit):
            p3.check_launch_sessions(dev=True)

    def test_unknown_game_blocks_launch(self):
        self.running.append(300)
        with self.assertRaises(SystemExit):
            p3.check_launch_sessions(dev=True)
