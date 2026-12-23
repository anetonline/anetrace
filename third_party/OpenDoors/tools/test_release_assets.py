"""Exercise the release checks without contacting GitHub."""

import json
from pathlib import Path
import tempfile
import unittest
from unittest.mock import patch

import release_assets as release


class ReleaseAssets(unittest.TestCase):
    def setUp(self):
        work = tempfile.TemporaryDirectory()
        self.addCleanup(work.cleanup)
        self.dist = Path(work.name)
        self.tag = "v6.4.0-rc1"
        self.version = self.tag[1:]
        self.names = release.archives(self.version)
        self.assertEqual(len(self.names), 13)
        for name in self.names:
            (self.dist / name).write_bytes(name.encode())
        self.draft = {"id": 42, "tag_name": self.tag, "draft": True}
        self.releases = [self.draft]
        self.assets = []
        self.commands = []
        self.after_upload = lambda: None
        client = patch.object(release, "gh", side_effect=self.gh)
        client.start()
        self.addCleanup(client.stop)

    def gh(self, *args):
        if args[0] == "api":
            records = self.assets if "/assets" in args[-1] else self.releases
            return json.dumps([records[:1], records[1:]])
        self.commands.append(args)
        if args[1] == "create":
            self.assertIn("--draft", args)
            self.assertIn("--verify-tag", args)
            self.releases.append(self.draft)
        elif args[1] == "upload":
            self.assertEqual(args[3], "--clobber")
            self.assets = [{"name": path.name, "size": path.stat().st_size,
                            "state": "uploaded", "digest": "sha256:" + release.digest(path)}
                           for path in map(Path, args[4:])]
            self.after_upload()

    def publish(self):
        release.collect(self.dist, self.version)
        release.publish(self.dist, self.tag)

    def test_clean_release(self):
        self.releases.clear()
        self.publish()
        self.assertEqual(self.commands[0][1], "create")
        self.assertIn("--prerelease=true", self.commands[0])
        self.assertEqual({a["name"] for a in self.assets}, self.names | {"SHA256SUMS"})
        self.assertIn("--draft=false", self.commands[-1])

    def test_retry(self):
        self.assets = [{"name": name} for name in self.names]
        self.after_upload = lambda: self.assets[0].update(digest=None)
        self.publish()
        self.assertIn("--draft=false", self.commands[-1])

    def test_superseded_asset(self):
        self.assets = [{"name": "SHA256SUMS"}, {"name": "obsolete-sdk.zip"}]
        with self.assertRaisesRegex(ValueError, "obsolete-sdk"):
            self.publish()
        self.assertFalse(self.commands)

    def test_published_release(self):
        self.draft["draft"] = False
        with self.assertRaises(ValueError):
            self.publish()
        self.assertFalse(self.commands)

    def test_changed_after_collection(self):
        release.collect(self.dist, self.version)
        (self.dist / next(iter(self.names))).write_bytes(b"changed")
        with self.assertRaisesRegex(ValueError, "changed"):
            release.publish(self.dist, self.tag)
        self.assertFalse(self.commands)

    def test_changed_draft(self):
        self.after_upload = lambda: self.draft.update(id=43)
        with self.assertRaisesRegex(ValueError, "draft changed"):
            self.publish()
        self.assertFalse(any("--draft=false" in cmd for cmd in self.commands))

    def test_failed_lookup(self):
        with patch.object(release, "pages", side_effect=OSError("lookup failed")):
            with self.assertRaises(OSError):
                self.publish()
        self.assertFalse(self.commands)

    def test_bad_upload(self):
        for change in (lambda: self.assets.pop(),
                       lambda: self.assets.append({"name": "extra.zip"}),
                       lambda: self.assets[0].update(state="starter"),
                       lambda: self.assets[0].update(size=0),
                       lambda: self.assets[0].update(digest="sha256:" + "0" * 64)):
            with self.subTest(change=change):
                self.assets = []
                self.after_upload = change
                with self.assertRaises(ValueError):
                    self.publish()
                self.assertFalse(any("--draft=false" in cmd for cmd in self.commands))
                (self.dist / "SHA256SUMS").unlink()

    def test_local_substitution_and_empty_archive(self):
        path = self.dist / next(iter(self.names))
        wrong = self.dist / "wrong.zip"
        path.rename(wrong)
        with self.assertRaisesRegex(ValueError, "wrong.zip"):
            release.collect(self.dist, self.version)
        wrong.rename(path)
        path.write_bytes(b"")
        with self.assertRaisesRegex(ValueError, "empty"):
            release.collect(self.dist, self.version)


if __name__ == "__main__":
    unittest.main()
