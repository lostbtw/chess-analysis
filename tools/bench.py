"""Runs `chess bench` and appends one row to results/bench.csv.

Usage:  python tools/bench.py LABEL DEPTH [engine options...]
Example: python tools/bench.py baseline-no-ordering 5
"""

import csv
import subprocess
import sys
from datetime import date
from pathlib import Path

PROJECT_ROOT = Path(__file__).resolve().parents[1]
ENGINE_PATH = PROJECT_ROOT / "build" / ("chess.exe" if sys.platform == "win32" else "chess")
RESULTS_PATH = PROJECT_ROOT / "results" / "bench.csv"
COLUMNS = ["date", "label", "commit", "depth", "options", "nodes", "seconds", "nodes_per_second"]


def git_output(*arguments):
    return subprocess.run(["git", *arguments], cwd=PROJECT_ROOT, capture_output=True, text=True).stdout.strip()


def current_commit():
    commit = git_output("rev-parse", "--short", "HEAD")
    has_uncommitted_changes = bool(git_output("status", "--porcelain", "--untracked-files=no"))
    return commit + "-dirty" if has_uncommitted_changes else commit


def main():
    if len(sys.argv) < 3:
        sys.exit(__doc__)
    label, depth, options = sys.argv[1], sys.argv[2], sys.argv[3:]

    run = subprocess.run([str(ENGINE_PATH), "bench", depth, *options], capture_output=True, text=True)
    if run.returncode != 0:
        sys.exit(run.stderr or "engine failed")

    total_line = run.stdout.strip().splitlines()[-1].split()
    nodes, seconds = int(total_line[2]), float(total_line[4])

    RESULTS_PATH.parent.mkdir(exist_ok=True)
    is_new_file = not RESULTS_PATH.exists()
    with open(RESULTS_PATH, "a", newline="") as results_file:
        writer = csv.writer(results_file)
        if is_new_file:
            writer.writerow(COLUMNS)
        writer.writerow([date.today(), label, current_commit(), depth, " ".join(options), nodes,
                         f"{seconds:.3f}", int(nodes / seconds) if seconds > 0 else 0])
    print(f"{label}: depth {depth}, {nodes} nodes, {seconds:.3f} s")


main()
