#!/usr/bin/env python3
"""Inline local template includes (both .hpp and .cpp) for submission."""

from __future__ import annotations

import os
import re
import sys
import tempfile
from pathlib import Path

INCLUDE_RE = re.compile(r'^\s*#\s*include\s*([<"])([^>"]+)[>"]\s*(?://.*)?$')


def resolve_template(name: str, including_file: Path, root: Path, quoted: bool = True) -> Path | None:
    """Resolve includes that point to files in templa/, with or without suffix."""
    include = Path(name)
    candidates: list[Path] = []
    if include.is_absolute():
        candidates.append(include)
    else:
        # Angle includes search include roots, not the including file's directory.
        # Otherwise a standard header can incorrectly resolve to a local forwarding header.
        if quoted:
            candidates.append(including_file.parent / include)
        candidates.extend((root / include, root / "templa" / include))

    expanded: list[Path] = []
    for candidate in candidates:
        expanded.append(candidate)
        if candidate.suffix == ".cpp":
            expanded.append(candidate.with_suffix(".hpp"))
        elif not candidate.suffix:
            expanded.extend(candidate.with_suffix(ext) for ext in (".hpp", ".cpp", ".h"))

    template_root = (root / "templa").resolve()
    for candidate in expanded:
        try:
            resolved = candidate.resolve(strict=True)
            resolved.relative_to(template_root)
        except (OSError, ValueError):
            continue
        if resolved.is_file():
            return resolved
    return None


def display_path(path: Path, root: Path) -> str:
    try:
        return path.relative_to(root).as_posix()
    except ValueError:
        return str(path)


def expand(path: Path, root: Path, seen: set[Path], stack: list[Path]) -> str:
    path = path.resolve(strict=True)
    if path in stack:
        cycle = " -> ".join(display_path(p, root) for p in [*stack, path])
        raise RuntimeError(f"template include cycle: {cycle}")
    if path in seen:
        return ""
    seen.add(path)
    stack.append(path)

    label = display_path(path, root)
    output: list[str] = [f"// ---- begin {label} ----\n"]
    for line in path.read_text(encoding="utf-8").splitlines(keepends=True):
        # Expansion already deduplicates files; pragma once is invalid in a main translation unit.
        if re.fullmatch(r'\s*#\s*pragma\s+once\s*(?://[^\n]*)?\s*', line):
            continue
        match = INCLUDE_RE.match(line.rstrip("\n"))
        if match:
            included = resolve_template(match.group(2), path, root, quoted=match.group(1) == '"')
            if included is not None:
                output.append(expand(included, root, seen, stack))
                continue
        output.append(line)
    output.append(f"\n// ---- end {label} ----\n")
    stack.pop()
    return "".join(output)


def main() -> int:
    if len(sys.argv) != 4:
        print("usage: expand_templates.py SOURCE OUTPUT ROOT", file=sys.stderr)
        return 2
    source, output, root = (Path(arg).resolve() for arg in sys.argv[1:])
    try:
        contents = expand(source, root, set(), [])
        output.parent.mkdir(parents=True, exist_ok=True)
        fd, temp_name = tempfile.mkstemp(prefix=f".{output.name}.", dir=output.parent)
        try:
            with os.fdopen(fd, "w", encoding="utf-8", newline="") as stream:
                stream.write(contents)
            os.replace(temp_name, output)
        finally:
            if os.path.exists(temp_name):
                os.unlink(temp_name)
    except (OSError, RuntimeError, UnicodeError) as error:
        print(f"insert failed: {error}", file=sys.stderr)
        return 1
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
