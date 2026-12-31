"""Verify storage migration and recovery using an isolated title and profiles."""

import importlib.util
from pathlib import Path
import tempfile
import unittest
from unittest.mock import patch


script = Path(__file__).resolve().parents[2] / "pipeline/cascade_storage.py"
spec = importlib.util.spec_from_file_location("cascade_storage", script)
storage = importlib.util.module_from_spec(spec)
spec.loader.exec_module(storage)


class StorageMigration(unittest.TestCase):
    def setUp(self):
        temp = tempfile.TemporaryDirectory()
        self.addCleanup(temp.cleanup)
        # migrate() resolves its source before invoking the link operation.
        # Windows runners may expose the temp directory under its 8.3 alias.
        self.root = Path(temp.name).resolve(strict=True)
        self.library = self.root / "library"
        self.app = self.library / "decrypted/PCSB00232/app0_patched"
        self.app.mkdir(parents=True)
        (self.app / "fixture.bin").write_bytes(b"game")
        self.recomp = self.app.parent / "recomp/fs"
        self.recomp.mkdir(parents=True)
        storage.make_directory_link(self.recomp / "app0", self.app)
        self.legacy = self.root / "default"
        self.store = self.root / "personal"
        self.named = self.store / ("a" * 32)
        for profile in (self.legacy, self.named):
            (profile / "fs").mkdir(parents=True)
            (profile / "fs/app0.link").write_text(str(self.app), encoding="utf-8")
            (profile / "settings.ini").write_text("input_mode = kbm", encoding="utf-8")
        (self.store / "active.txt").write_text(self.named.name, encoding="utf-8")
        self.env = {"ATIV_DUMP": str(self.library), "ATIV_CODBOD_LEGACY_PROFILE": str(self.legacy),
                    "ATIV_CODBOD_PROFILE_STORE": str(self.store)}
        self.dest = self.root / "destination"
        self.dest.mkdir()

    def test_move_recovers_after_link_creation_error(self):
        original_link = storage.make_directory_link

        def guarded_link(path, target):
            if path == self.library:
                raise OSError("fixture: original path is temporarily locked")
            return original_link(path, target)

        with patch.object(storage, "make_directory_link", guarded_link), self.assertRaises(OSError):
            storage.migrate("move", self.dest, self.env)
        self.assertEqual((self.app / "fixture.bin").read_bytes(), b"game")
        self.assertTrue((self.legacy / "launcher" / storage.PENDING).is_file())
        storage.migrate("recover", None, self.env)
        self.assertEqual(self.library.resolve(), self.dest / "library")
        self.assertEqual((self.recomp / "app0/fixture.bin").read_bytes(), b"game")

    def test_portable_data_can_be_edited_and_relocated(self):
        (self.store / ".removed-private").mkdir()
        (self.named / ".progress-backup-old").mkdir()
        storage.migrate("portable", self.dest, self.env)
        active = self.dest / "profiles/personal"
        self.assertEqual({p.name for p in active.iterdir()}, {"active.txt", self.named.name})
        self.assertFalse((active / self.named.name / ".progress-backup-old").exists())
        moved = self.root / "relocated"
        self.dest.rename(moved)
        storage.migrate("portable", moved, self.env)
        copy = moved / "library" / self.recomp.relative_to(self.library) / "app0/fixture.bin"
        copy.write_bytes(b"relocated copy")
        self.assertEqual((self.app / "fixture.bin").read_bytes(), b"game")
        mount = moved / "profiles/default/fs/app0.link"
        self.assertEqual((mount.parent / mount.read_text().strip() / "fixture.bin").read_bytes(), b"relocated copy")

    def test_nested_or_external_link_leaves_destination_untouched(self):
        external = self.root / "external"
        external.mkdir()
        storage.make_directory_link(self.library / "external", external)
        with self.assertRaises(ValueError):
            storage.migrate("portable", self.dest, self.env)
        self.assertEqual(list(self.dest.iterdir()), [])
        self.assertEqual((self.app / "fixture.bin").read_bytes(), b"game")
        self.assertFalse((self.legacy / "launcher" / storage.CONFIG).exists())


if __name__ == "__main__":
    unittest.main()
