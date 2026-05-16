from __future__ import annotations

import argparse
import os
import subprocess
from pathlib import Path


def get_script_name(wipe: bool) -> str:
    if wipe:
        return "wipe.bat" if os.name == "nt" else "wipe.sh"
    return "doall.bat" if os.name == "nt" else "doall.sh"


def get_command(script_name: str) -> list[str]:
    if os.name == "nt":
        return ["cmd", "/c", script_name]
    return ["bash", script_name]



def run_doall(directory: Path, script_name: str, dry_run: bool = False) -> bool:
    script_path = directory / script_name
    if not script_path.is_file():
        print(f"Skip: {script_path} not found.")
        return True

    print(f"Run: {script_path}")
    if dry_run:
        return True

    completed = subprocess.run(get_command(script_name), cwd=directory)
    if completed.returncode != 0:
        print(f"Failed: {script_path} (exit code {completed.returncode})")
        return False

    return True


def main() -> int:
    parser = argparse.ArgumentParser(
        description="Run doall.bat on Windows or doall.sh on other systems inside each subfolder of a directory."
    )
    parser.add_argument(
        "root",
        nargs="?",
        type=Path,
        default=Path(__file__).resolve().parent,
        help="Root directory to process. Defaults to the directory that contains this script.",
    )
    parser.add_argument(
        "--dry-run",
        action="store_true",
        help="Show what would be run without executing anything.",
    )
    parser.add_argument(
        "--wipe",
        action="store_true",
        help="do wipe.bat/sh instead of doall",
    )
    args = parser.parse_args()

    root = args.root.resolve()
    if not root.is_dir():
        print(f"Error: {root} is not a directory.")
        return 1

    script_name = get_script_name(wipe=args.wipe)
    executed = 0
    failed = 0

    for child in sorted(root.iterdir(), key=lambda path: path.name.lower()):
        if child.is_dir():
            if run_doall(child, script_name, dry_run=args.dry_run):
                executed += 1
            else:
                executed += 1
                failed += 1

    action = "Would run" if args.dry_run else "Ran"
    print(f"Done. {action} {executed} doall scripts.")
    if failed:
        print(f"Failed {failed} doall scripts.")
        return 1
    return 0


if __name__ == "__main__":
    raise SystemExit(main())