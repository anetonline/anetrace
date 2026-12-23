"""Exercise version drift in a checkout without changing the release inputs."""

import re
import unittest
from unittest.mock import patch

import check_version


class BindingVersions(unittest.TestCase):
    def test_match(self):
        with patch("sys.argv", ["check_version.py"]):
            check_version.main()

    def test_drift(self):
        read = check_version.read
        for path in ("rust/opendoors-sys/Cargo.toml", "rust/opendoors/Cargo.toml",
                     "python/Cargo.toml", "go.mod"):
            with self.subTest(path=path):
                if path == "go.mod":
                    stale = re.sub(r"/v\d+$", "", read(path), flags=re.MULTILINE)
                else:
                    stale = re.sub(r'^version = ".*"$', 'version = "0.0.0"',
                                   read(path), flags=re.MULTILINE)
                with patch("sys.argv", ["check_version.py"]), \
                        patch.object(check_version, "read", lambda p: stale if p == path else read(p)):
                    with self.assertRaisesRegex(SystemExit, re.escape(path)):
                        check_version.main()


if __name__ == "__main__":
    unittest.main()
