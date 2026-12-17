"""Use a throwaway local repository for publication and archive checks."""

from io import BytesIO
from pathlib import Path
import tarfile
import subprocess
from tempfile import TemporaryDirectory
import unittest

from check_publication import audit, forbidden_path, git
from package_source import source_archive


class PublicationTest(unittest.TestCase):
    def setUp(self):
        tmp = TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.root = Path(tmp.name)
        self.git("init", "-q")
        self.git("config", "user.name", "Test")
        self.git("config", "user.email", "test@example.invalid")
        self.git("config", "commit.gpgsign", "false")

    def git(self, *args):
        subprocess.run(["git", *args], cwd=self.root, check=True, capture_output=True)

    def test_paths(self):
        for name in (
            ".aws/credentials",
            ".codex/notes.md",
            ".build/test",
            ".env.local",
            "DEFAULT.XBE",
            "backup.ISO",
            "assets/scene.dds",
            "default_xbe_dump.txt",
            "media/movie.XMV",
            "reference/mesh.con",
            "scratch/notes.txt",
        ):
            with self.subTest(path=name):
                self.assertTrue(forbidden_path(name))
        for name in ("Build", "src/model/shaders/lit.vsh", "tools/xbe.py"):
            self.assertFalse(forbidden_path(name))

    def test_removed_input_and_reused_name(self):
        (self.root / "main.cpp").write_text("// 日本語\n")
        self.git("add", "main.cpp")
        self.git("commit", "-qm", "test source")
        self.git("mv", "main.cpp", "original.Xbe")
        self.git("commit", "-qm", "same blob under a private name")
        self.git("mv", "original.Xbe", "main.cpp")
        self.git("commit", "-qm", "restore")
        (self.root / "local.iso").write_bytes(b"private\0file")
        self.assertEqual(audit(self.root), (1, []))
        _, errors = audit(self.root, history=True)
        self.assertEqual(len(errors), 1)
        self.assertIn("original.Xbe", errors[0])

    def test_index_only(self):
        path = self.root / "fake.cpp"
        path.write_bytes(b"XBEH\0\0")
        (self.root / "link").symlink_to(path)
        self.git("add", "fake.cpp", "link")
        path.write_text("innocent replacement")
        _, errors = audit(self.root)
        self.assertEqual(len(errors), 2)
        self.assertIn("fake.cpp", errors[0])
        self.assertIn("link", errors[1])

    def test_archive_uses_only_the_requested_commit(self):
        source = self.root / "source.cpp"
        source.write_text("committed")
        self.git("add", source.name)
        self.git("commit", "-qm", "release")
        commit = git(self.root, "rev-parse", "HEAD").decode().strip()
        name, data = source_archive(self.root, commit)
        source.write_text("local edits")
        (self.root / "local.iso").write_bytes(b"private")
        self.assertEqual((name, data), source_archive(self.root, commit))
        with tarfile.open(fileobj=BytesIO(data), mode="r:gz") as archive:
            files = [item for item in archive if item.isfile()]
            self.assertEqual(len(files), 1)
            self.assertEqual(archive.extractfile(files[0]).read(), b"committed")
