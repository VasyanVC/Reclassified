"""Exercise the actual archive reader with generated fixtures and no game data."""
import importlib.util
from pathlib import Path
import shutil
import sys
import tempfile
import unittest
from unittest.mock import patch
from types import ModuleType
import zipfile


script = Path(__file__).resolve().parents[2] / "pipeline/cascade_source.py"
spec = importlib.util.spec_from_file_location("archive_test_subject", script)
reader = importlib.util.module_from_spec(spec)
# Only the identity reader is used in this test. Never load an installed library.
stubs = {name: ModuleType(name) for name in ("packs", "vitarecomp", "cascade_identity")}
with patch.dict(sys.modules, stubs):
    spec.loader.exec_module(reader)
reader.SEVEN_ZIP = Path(shutil.which("7z") or "C:/Program Files/7-Zip/7z.exe")


def identity(path):
    kind, title, version = (Path(path) / "sce_sys/param.sfo").read_text("ascii").split()
    return kind, title, version, "", ""


reader.packs.identity = identity
GAME = b"game PCSB00232 1.00"
PATCH = b"update PCSB00232 1.02"


class ArchiveTests(unittest.TestCase):
    def setUp(self):
        self.temp = tempfile.TemporaryDirectory()
        self.addCleanup(self.temp.cleanup)
        self.root = Path(self.temp.name)
        prev = tempfile.tempdir
        self.addCleanup(setattr, tempfile, "tempdir", prev)
        tempfile.tempdir = str(self.root)

    def archive(self, name, entries):
        path = self.root / name
        with zipfile.ZipFile(path, "x") as z:
            for label, data in entries.items():
                if isinstance(data, bytes):
                    z.writestr(label + "/sce_sys/param.sfo", data)
                else:
                    z.write(data, label + ".zip")
        return path

    def reject(self, path):
        with self.assertRaises(ValueError):
            reader.inspect_archive(path)
        self.assertFalse(list(self.root.glob("reclassified-source-*")))

    def test_nested_and_renamed(self):
        update = self.archive("other.zip", {"prefix/ゲーム": PATCH})
        inner = self.archive("inside.zip", {"папка/更新": update})
        top = self.archive("outer.zip", {"patch/other": GAME, "part 2": inner})
        result = reader.inspect_archive(top)
        self.assertEqual({s["kind"] for s in result["sources"]}, {"game", "update"})
        self.assertTrue(all(Path(s["path"]).is_relative_to(result["directory"]) for s in result["sources"]))

    def test_mixed_and_duplicate(self):
        for i, bad in enumerate((b"update PCSE00097 1.02", GAME, b"update PCSB00232 1.99")):
            inner = self.archive(f"additional{i}.zip", {"a": bad})
            self.reject(self.archive(f"set{i}.zip", {"base": GAME, "add": inner}))

    def test_total_size_and_depth(self):
        inner = self.archive("game.zip", {"inner": GAME})
        outer = self.archive("1.zip", {"step": inner})
        with patch.object(reader, "ARCHIVE_LIMIT", inner.stat().st_size):
            self.reject(outer)
        wrapped = self.archive("2.zip", {"step": outer})
        self.reject(self.archive("3.zip", {"step": wrapped}))


if __name__ == "__main__":
    unittest.main()
