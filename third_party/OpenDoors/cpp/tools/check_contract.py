#!/usr/bin/env python3
# SPDX-License-Identifier: LGPL-2.0-or-later
"""Compare C++ coverage and direct V6 dependencies with the native inventory."""
import csv
import json
from pathlib import Path
import re


ROOT = Path(__file__).resolve().parents[2]


# Counted output and C++ formatting cover several C spellings.
EQUIVALENT = {
    "od_disp_str": "od_disp",
    "ODScrnDisplayChar": "ODScrnDisplayBuffer",
    "ODScrnDisplayString": "ODScrnDisplayBuffer",
    "ODScrnPrintf": "ODScrnDisplayBuffer",
}


# C++ provides counted conversions directly in its text header.
TEXT_EQUIVALENT = {
    "od_cp437_to_unicode": "to_utf8",
    "od_cp437_to_utf8": "to_utf8",
    "od_unicode_to_cp437": "from_utf8",
    "od_utf8_to_cp437": "encode_cp437",
}


def check():
    contract = json.loads((ROOT / "tests/acceptance/public-contract.json").read_text())
    native = {(row["kind"], row["name"]): row for row in contract["coverage"]}
    cpp = ROOT / "cpp"
    tests = {p.stem for p in (cpp / "tests").glob("*.cpp")}
    cmake = (cpp / "CMakeLists.txt").read_text()
    # The C acceptance inventory originally listed only DOS for ODStat.
    # Verify the installed headers' static Windows console guards directly.
    sdk = (ROOT / "include/ODStat.h").read_text()
    console = (ROOT / "include/opendoors/detail/console.hpp").read_text()
    for guard in ("ODPLAT_WIN32", "OD_WINDOWS_CONSOLE", "OD_WIN32_STATIC"):
        if f"defined({guard})" not in console or (
                guard != "OD_WIN32_STATIC" and f"defined({guard})" not in sdk):
            raise SystemExit(f"review console SDK guard {guard}")
    mapped = set()
    dependencies = {"function": set(), "control-field": set(),
                    "personality-function": set(), "personality-global": set()}
    with (cpp / "contract.tsv").open(encoding="utf-8") as file:
        for group in csv.DictReader(file, delimiter="\t"):
            kind, owner = group["kind"], group["owner"]
            if not group["disposition"] or not group["names"].split():
                raise SystemExit(f"empty contract group {group}")
            if owner != "native" and (owner not in tests or f"tests/{owner}.cpp" not in cmake):
                raise SystemExit(f"unknown test owner {owner}")
            for name in group["names"].split():
                key = kind, name
                if key in mapped or key not in native:
                    raise SystemExit(f"duplicate or unknown {key}")
                mapped.add(key)
                row = native[key]
                if kind in dependencies and owner == "native":
                    raise SystemExit(f"missing C++ owner for {key}")
                if owner == "native":
                    if not row["evidence"] or not set(row["evidence"]) <= contract["tests"].keys():
                        raise SystemExit(f"missing native test evidence for {key}")
                elif kind.startswith("personality-"):
                    if (not re.search(rf"\b{name}\b", sdk)
                            or "personality.sdk" not in row["evidence"]
                            or not {"dos16", "dos32"} <= set(row["platforms"])):
                        raise SystemExit(f"review console personality SDK for {key}")
                elif name in {
                        "od_parse_cmd_line_cons", "od_app_icon", "od_cmd_show",
                        "ODPLAT_WIN32", "OD_WIN32_STATIC"}:
                    if "windows" not in row["platforms"]:
                        raise SystemExit(f"review Windows support for {key}")
                elif name == "od_notify_hangup":
                    if row["platforms"] != ["unix"]:
                        raise SystemExit(f"review Unix support for {key}")
                elif not {"unix", "windows"} <= set(row["platforms"]):
                    raise SystemExit(f"review platform-specific use of {key}")
                if kind == "function" and name in TEXT_EQUIVALENT:
                    method = TEXT_EQUIVALENT[name]
                    header = (ROOT / "include/opendoors/text.hpp").read_text()
                    test = (cpp / f"tests/{owner}.cpp").read_text()
                    if (f"inline std::string {method}(" not in header
                            or f"opendoors::{method}(" not in test):
                        raise SystemExit(f"missing C++ conversion or test for {name}")
                elif kind in dependencies:
                    dependencies[kind].add(EQUIVALENT.get(name, name))
    if mapped != native.keys():
        raise SystemExit(f"unreviewed public entries {native.keys() - mapped}")
    source = "\n".join(p.read_text(encoding="utf-8")
                       for p in (ROOT / "include/opendoors").rglob("*.hpp"))
    source = re.sub(r"//[^\n]*|/\*.*?\*/", "", source, flags=re.S)
    names = set(re.findall(r"\b\w+\b", source))
    for kind, covered in dependencies.items():
        used = {name for k, name in native if k == kind and name in names}
        if covered != used:
            raise SystemExit(f"review C++ {kind} mapping {covered ^ used}")
    print(f"C++ scope covers {len(mapped)} entries, including "
          f"{len(dependencies['function'])} native function references and "
          f"{len(dependencies['control-field'])} control fields")


if __name__ == "__main__":
    check()
