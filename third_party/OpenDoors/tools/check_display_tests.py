"""Require every platform display case to have run successfully in CTest."""

import argparse
import xml.etree.ElementTree as ET


def check(report, platform):
    required = {"acceptance.local_bitmap", "acceptance.local_bitmap_remote"}
    required.add("acceptance.windows_console_wide_window" if platform == "Windows"
                 else "acceptance.unix_local_display")
    for case in report.findall("testcase"):
        if case.get("status") == "run" and not any(
                case.find(tag) is not None for tag in ("failure", "error", "skipped")):
            required.discard(case.get("name"))
    if required:
        raise SystemExit("Display tests missing, skipped or failed: " + ", ".join(sorted(required)))


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("platform", choices=["Linux", "Windows"])
    parser.add_argument("report")
    args = parser.parse_args()
    check(ET.parse(args.report), args.platform)
