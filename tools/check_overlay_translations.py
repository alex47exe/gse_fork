#!/usr/bin/env python3
"""Validate and report coverage for overlay translation tables.

Usage:
  python tools/check_overlay_translations.py
  python tools/check_overlay_translations.py --details German
  python tools/check_overlay_translations.py --json

The script checks that the translation arrays in
overlay_experimental/overlay/steam_overlay_translations.h match the language list
declared in overlay_experimental/steam_overlay.cpp, reports entries that are
empty or still identical to English, validates that translations preserve
printf placeholders, ImGui hidden IDs, newline escapes, and the 256-byte buffer,
and verifies that every table is referenced by overlay UI code and registered
with the native overlay's font builder.
"""

from __future__ import annotations

import argparse
import json
import re
import sys
from pathlib import Path

REPO_ROOT = Path(__file__).resolve().parent.parent
TRANSLATIONS_HEADER = REPO_ROOT / "overlay_experimental" / "overlay" / "steam_overlay_translations.h"
OVERLAY_SOURCE = REPO_ROOT / "overlay_experimental" / "steam_overlay.cpp"
REFERENCE_SOURCES = (
    REPO_ROOT / "overlay_experimental" / "steam_overlay.cpp",
    REPO_ROOT / "overlay_experimental" / "steam_overlay_stats.cpp",
    REPO_ROOT / "overlay_experimental" / "gse_reshade_overlay_addon.cpp",
)

ARRAY_RE = re.compile(
    r"const\s+char\s+(translation[A-Za-z0-9_]+)\s*\[\s*TRANSLATION_NUMBER_OF_LANGUAGES\s*\]"
    r"\s*\[\s*TRANSLATION_BUFFER_SIZE\s*\]\s*=\s*\{(.*?)\n\};",
    re.S,
)
ENTRY_RE = re.compile(r'u8"((?:[^"\\]|\\.)*)"')
LANGUAGE_LIST_RE = re.compile(r"valid_languages\s*\[\s*\]\s*=\s*\{(.*?)\n\};", re.S)
STRING_RE = re.compile(r'"([^"]+)"')
CONST_RE = re.compile(r"TRANSLATION_NUMBER_OF_LANGUAGES\s*=\s*(\d+)")
REFERENCE_RE = re.compile(
    r"\btranslation_get\(\s*(translation[A-Z][A-Za-z0-9_]*)"
    r"|\b(translation[A-Z][A-Za-z0-9_]*)\s*\["
)
FALLBACK_CALL_RE = re.compile(
    r"\btranslation_get\(\s*(translation[A-Z][A-Za-z0-9_]*)\s*,\s*"
    r"[A-Za-z_][A-Za-z0-9_]*\s*,\s*(?:u8)?\"((?:[^\"\\]|\\.)*)\"\s*\)"
)
PLACEHOLDER_RE = re.compile(
    r"%(?:\d+\$)?(?:%|[-+#0]*\d*(?:\.\d+)?(?:hh|h|ll|l|z|j|t)?[diuoxXfFeEgGaAcsp])"
)
BUFFER_SIZE = 256


def decode_c_string(value: str) -> bytes:
    """Decode a C string literal body into UTF-8 bytes for length checks."""
    out = bytearray()
    i = 0
    escapes = {"n": b"\n", "r": b"\r", "t": b"\t", "\\": b"\\", '"': b'"', "'": b"'"}
    while i < len(value):
        ch = value[i]
        if ch != "\\":
            out.extend(ch.encode("utf-8"))
            i += 1
            continue
        if i + 1 >= len(value):
            out.extend(b"\\")
            break
        nxt = value[i + 1]
        if nxt in escapes:
            out.extend(escapes[nxt])
            i += 2
        elif nxt == "x" and i + 3 < len(value):
            out.append(int(value[i + 2 : i + 4], 16))
            i += 4
        elif nxt == "u" and i + 5 < len(value):
            out.extend(chr(int(value[i + 2 : i + 6], 16)).encode("utf-8"))
            i += 6
        elif nxt == "U" and i + 9 < len(value):
            out.extend(chr(int(value[i + 2 : i + 10], 16)).encode("utf-8"))
            i += 10
        else:
            out.extend(nxt.encode("utf-8"))
            i += 2
    return bytes(out)


def hidden_id_suffix(value: str) -> str | None:
    pos = value.find("##")
    return value[pos:] if pos >= 0 else None


def validate_translation_entry(english: str, value: str) -> list[str]:
    problems: list[str] = []
    english_placeholders = PLACEHOLDER_RE.findall(english)
    value_placeholders = PLACEHOLDER_RE.findall(value)
    if english_placeholders != value_placeholders:
        problems.append(
            f"placeholder mismatch ({english_placeholders!r} vs {value_placeholders!r})"
        )
    if hidden_id_suffix(english) != hidden_id_suffix(value):
        problems.append(
            f"hidden ID mismatch ({hidden_id_suffix(english)!r} vs {hidden_id_suffix(value)!r})"
        )
    if english.count("\\n") != value.count("\\n"):
        problems.append("newline escape count mismatch")
    byte_length = len(decode_c_string(value))
    if byte_length >= BUFFER_SIZE:
        problems.append(f"UTF-8 length {byte_length} exceeds {BUFFER_SIZE - 1} bytes")
    return problems


def parse_translations(text: str) -> tuple[int | None, dict[str, list[str]]]:
    const_match = CONST_RE.search(text)
    expected_languages = int(const_match.group(1)) if const_match else None

    arrays: dict[str, list[str]] = {}
    for match in ARRAY_RE.finditer(text):
        name = match.group(1)
        body = match.group(2)
        entries = ENTRY_RE.findall(body)
        # Entries omitted after the prefix are zero-initialized (empty) and fall
        # back to English via translation_get().
        if expected_languages and len(entries) < expected_languages:
            entries.extend([""] * (expected_languages - len(entries)))
        arrays[name] = entries
    return expected_languages, arrays


def parse_languages(text: str) -> list[str]:
    match = LANGUAGE_LIST_RE.search(text)
    if not match:
        return []
    return STRING_RE.findall(match.group(1))


def find_referenced_tables(root: Path) -> set[str]:
    names: set[str] = set()
    for source in REFERENCE_SOURCES:
        path = root / source.relative_to(REPO_ROOT)
        if not path.exists():
            continue
        for match in REFERENCE_RE.finditer(path.read_text(encoding="utf-8")):
            names.add(match.group(1) or match.group(2))
    return names


def extract_function_body(text: str, signature: str) -> str | None:
    start = text.find(signature)
    if start < 0:
        return None
    pos = text.find("{", start)
    if pos < 0:
        return None
    depth = 0
    i = pos
    state: str | None = None
    while i < len(text):
        ch = text[i]
        if state == "line":
            if ch == "\n":
                state = None
        elif state == "block":
            if text.startswith("*/", i):
                state = None
                i += 1
        elif state in ('"', "'"):
            if ch == "\\":
                i += 1
            elif ch == state:
                state = None
        elif text.startswith("//", i):
            state = "line"
            i += 1
        elif text.startswith("/*", i):
            state = "block"
            i += 1
        elif ch in ('"', "'"):
            state = ch
        elif ch == "{":
            depth += 1
        elif ch == "}":
            depth -= 1
            if depth == 0:
                return text[pos + 1 : i]
        i += 1
    return None


def language_names_from_header(text: str, count: int) -> list[str]:
    # The header convention is: // <index> - <Language name>
    names: list[str] = [""] * count
    for index, name in re.findall(r"//\s*(\d+)\s*-\s*([^\r\n]+)", text):
        i = int(index)
        if 0 <= i < count and not names[i]:
            names[i] = name.strip()
    return names


def find_language_index(query: str, languages: list[str], names: list[str]) -> int | None:
    wanted = query.strip().lower()
    for i, code in enumerate(languages):
        if wanted in {code.lower(), names[i].lower()}:
            return i
    return None


def main() -> int:
    parser = argparse.ArgumentParser(description="Validate overlay translation tables and report coverage.")
    parser.add_argument("--details", metavar="LANGUAGE", help="list tables still using English for this language")
    parser.add_argument("--json", action="store_true", help="emit machine-readable JSON")
    parser.add_argument("--root", type=Path, default=REPO_ROOT, help="repository root")
    args = parser.parse_args()

    root = args.root.resolve()
    header_path = root / TRANSLATIONS_HEADER.relative_to(REPO_ROOT)
    overlay_path = root / OVERLAY_SOURCE.relative_to(REPO_ROOT)

    if not header_path.exists() or not overlay_path.exists():
        print(f"error: expected files not found under {root}", file=sys.stderr)
        return 2

    header_text = header_path.read_text(encoding="utf-8")
    overlay_text = overlay_path.read_text(encoding="utf-8")

    expected_languages, arrays = parse_translations(header_text)
    languages = parse_languages(overlay_text)
    header_names = language_names_from_header(header_text, len(languages))

    errors: list[str] = []
    if expected_languages is None:
        errors.append("TRANSLATION_NUMBER_OF_LANGUAGES constant not found")
    elif expected_languages != len(languages):
        errors.append(
            f"TRANSLATION_NUMBER_OF_LANGUAGES={expected_languages} but valid_languages has {len(languages)} entries"
        )
    if not arrays:
        errors.append("no translation arrays found")

    bad_lengths = {name: len(entries) for name, entries in arrays.items() if expected_languages and len(entries) != expected_languages}
    empty_by_language: dict[int, list[str]] = {i: [] for i in range(len(languages))}
    same_as_english: dict[int, list[str]] = {i: [] for i in range(len(languages))}

    for name, entries in arrays.items():
        if len(entries) != len(languages):
            continue
        english = entries[0] if entries else ""
        if not english.strip():
            errors.append(f"{name}: English fallback entry is empty")
        for i, value in enumerate(entries):
            if not value.strip():
                empty_by_language[i].append(name)
            if i > 0 and value == english:
                same_as_english[i].append(name)
            if i > 0 and value.strip():
                for problem in validate_translation_entry(english, value):
                    errors.append(f"{name} [{languages[i]}]: {problem}")

    defined_tables = set(arrays)
    referenced_tables = find_referenced_tables(root)
    missing_tables = sorted(referenced_tables - defined_tables)
    unused_tables = sorted(defined_tables - referenced_tables)
    fallback_tables: set[str] = set()
    for source in REFERENCE_SOURCES:
        source_path = root / source.relative_to(REPO_ROOT)
        if not source_path.exists():
            continue
        source_text = source_path.read_text(encoding="utf-8")
        total_calls = len(re.findall(r"\btranslation_get\s*\(", source_text))
        fallback_calls = list(FALLBACK_CALL_RE.finditer(source_text))
        if len(fallback_calls) != total_calls:
            errors.append(
                f"{source_path.name}: {total_calls - len(fallback_calls)} "
                "translation_get call(s) missing inline English fallback"
            )
        for fallback_call in fallback_calls:
            table_name, fallback = fallback_call.group(1), fallback_call.group(2)
            fallback_tables.add(table_name)
            entries = arrays.get(table_name)
            if entries and decode_c_string(fallback) != decode_c_string(entries[0]):
                errors.append(f"{source_path.name}: {table_name} inline English fallback mismatch")
    unwired_tables = sorted(defined_tables - fallback_tables)

    font_body = extract_function_body(overlay_text, "void Steam_Overlay::create_fonts()")
    if font_body is None:
        unregistered_font_tables = sorted(defined_tables)
        errors.append("Steam_Overlay::create_fonts() not found")
    else:
        font_registered = set(
            re.findall(r"AddText\(\s*(translation[A-Za-z0-9_]+)\s*\[", font_body)
        )
        unregistered_font_tables = sorted(defined_tables - font_registered)

    if bad_lengths:
        for name, length in sorted(bad_lengths.items()):
            errors.append(f"{name}: {length} entries, expected {expected_languages}")
    if missing_tables:
        errors.append("referenced translation symbols not defined: " + ", ".join(missing_tables))
    if unused_tables:
        errors.append("translation tables not referenced by overlay UI: " + ", ".join(unused_tables))
    if unwired_tables:
        errors.append(
            "translation tables not used via translation_get() with inline English fallback: "
            + ", ".join(unwired_tables)
        )
    if unregistered_font_tables:
        errors.append(
            "translation tables not registered in create_fonts(): "
            + ", ".join(unregistered_font_tables)
        )

    language_report = []
    for i, lang in enumerate(languages):
        name = header_names[i] if i < len(header_names) and header_names[i] else lang
        total = sum(1 for entries in arrays.values() if len(entries) == len(languages))
        unfinished = set(same_as_english[i]) | set(empty_by_language[i])
        translated = total - len(unfinished)
        language_report.append(
            {
                "index": i,
                "code": lang,
                "name": name,
                "translated": max(translated, 0),
                "total": total,
                "same_as_english": len(same_as_english[i]),
                "empty": len(empty_by_language[i]),
            }
        )

    if args.json:
        payload = {
            "languages": language_report,
            "arrays": len(arrays),
            "errors": errors,
            "missing_tables": missing_tables,
            "unused_tables": unused_tables,
            "unwired_tables": unwired_tables,
            "unregistered_font_tables": unregistered_font_tables,
        }
        if args.details:
            idx = find_language_index(args.details, languages, header_names)
            if idx is not None:
                payload["details"] = {
                    "language": languages[idx],
                    "same_as_english": sorted(same_as_english[idx]),
                    "empty": sorted(empty_by_language[idx]),
                }
        print(json.dumps(payload, indent=2, ensure_ascii=False))
    else:
        print(f"translation arrays: {len(arrays)}; language columns: {len(languages)} (constant: {expected_languages})")
        print(f"{'#':>2}  {'code':<12} {'name':<18} {'translated':>10}/{'total':<4} {'same-as-EN':>10} {'empty':>5}")
        for item in language_report:
            print(
                f"{item['index']:>2}  {item['code']:<12} {item['name']:<18} "
                f"{item['translated']:>10}/{item['total']:<4} {item['same_as_english']:>10} {item['empty']:>5}"
            )
        if args.details:
            idx = find_language_index(args.details, languages, header_names)
            if idx is None:
                print(f"unknown language: {args.details}", file=sys.stderr)
            else:
                print(f"\n{header_names[idx] or languages[idx]} ({languages[idx]}): same as English:")
                for name in sorted(same_as_english[idx]):
                    print(f"  {name}")
                if empty_by_language[idx]:
                    print("empty:")
                    for name in sorted(empty_by_language[idx]):
                        print(f"  {name}")
        if errors:
            print("\nerrors:", file=sys.stderr)
            for message in errors:
                print(f"  - {message}", file=sys.stderr)


    return 1 if errors else 0


if __name__ == "__main__":
    raise SystemExit(main())
