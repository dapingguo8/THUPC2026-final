from __future__ import annotations

import argparse
from pathlib import Path


def iter_tests_dirs(root: Path):
    for child in sorted(root.iterdir(), key=lambda path: path.name.lower()):
        if not child.is_dir():
            continue
        tests_dir = child / "tests"
        if tests_dir.is_dir():
            yield tests_dir


def rename_test_files(tests_dir: Path, dry_run: bool = False, reverse: bool = False) -> tuple[int, int]:
    renamed = 0
    skipped = 0

    for item in sorted(tests_dir.iterdir(), key=lambda path: path.name.lower()):
        if not item.is_file():
            continue
        if reverse:
            if item.suffix == ".in":
                target = item.with_suffix("")
            elif item.suffix == ".ans":
                target = item.with_suffix(".a")
            else:
                continue
        else:
            if item.suffix == "":
                target = item.with_name(item.name + ".in")
            elif item.suffix == ".a":
                target = item.with_suffix(".ans")

        if target.exists() and target != item:
            print(f"Skip: {item} -> {target} (target already exists)")
            skipped += 1
            continue

        action = "Would rename" if dry_run else "Rename"
        print(f"{action}: {item} -> {target}")
        if not dry_run:
            item.rename(target)
        renamed += 1

    return renamed, skipped


def main() -> int:
    parser = argparse.ArgumentParser(
        description="Rename files in each tests folder: extensionless files become .in and .a files become .ans."
    )
    parser.add_argument(
        "root",
        nargs="?",
        type=Path,
        default=Path(__file__).resolve().parent,
        help="Root directory that contains the subfolders to process. Defaults to the script directory.",
    )
    parser.add_argument(
        "--dry-run",
        action="store_true",
        help="Show what would be renamed without changing any files.",
    )
    parser.add_argument(
        "--reverse",
        action="store_true",
        help="Reverse the renaming: .in files become extensionless and .ans files become .a.",
    )
    args = parser.parse_args()

    root = args.root.resolve()
    if not root.is_dir():
        print(f"Error: {root} is not a directory.")
        return 1

    total_renamed = 0
    total_skipped = 0
    processed_dirs = 0

    for tests_dir in iter_tests_dirs(root):
        processed_dirs += 1
        renamed, skipped = rename_test_files(tests_dir, dry_run=args.dry_run, reverse=args.reverse)
        total_renamed += renamed
        total_skipped += skipped

    action = "Would rename" if args.dry_run else "Renamed"
    print(f"Done. {action} {total_renamed} files in {processed_dirs} tests folders.")
    if total_skipped:
        print(f"Skipped {total_skipped} conflicting files.")
        return 1
    return 0


if __name__ == "__main__":
    raise SystemExit(main())