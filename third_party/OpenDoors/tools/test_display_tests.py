"""Regression checks for the CTest reports used by display acceptance."""

import unittest
import xml.etree.ElementTree as ET

from check_display_tests import check


class DisplayReport(unittest.TestCase):
    def setUp(self):
        self.report = ET.Element("testsuite")
        for case in ("local_bitmap", "local_bitmap_remote", "unix_local_display"):
            ET.SubElement(self.report, "testcase", name="acceptance." + case, status="run")

    def test_platform_case_required(self):
        check(self.report, "Linux")
        with self.assertRaisesRegex(SystemExit, "windows_console_wide_window"):
            check(self.report, "Windows")
        self.report[2].set("name", "acceptance.windows_console_wide_window")
        check(self.report, "Windows")

    def test_incomplete_bitmap_run(self):
        for child in ("skipped", "failure", "error"):
            with self.subTest(child=child):
                result = ET.SubElement(self.report[0], child)
                with self.assertRaisesRegex(SystemExit, "local_bitmap"):
                    check(self.report, "Linux")
                self.report[0].remove(result)
        self.report[1].set("status", "notrun")
        with self.assertRaisesRegex(SystemExit, "local_bitmap_remote"):
            check(self.report, "Linux")


if __name__ == "__main__":
    unittest.main()
