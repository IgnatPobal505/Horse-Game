"""Compare the packaged games with a clean local build without modifying the checkout."""
from pathlib import Path
from tempfile import TemporaryDirectory
import filecmp
import shutil
import subprocess
import sys

ROOT = Path(__file__).resolve().parents[1]
OUTPUTS = ("web", "offline", "ios/HorseGame/game")


def files(base):
    return {p.relative_to(base) for name in OUTPUTS for p in (base / name).rglob("*")
            if p.is_file() and p.name != ".DS_Store"}


def main():
    with TemporaryDirectory() as directory:
        clean = Path(directory)
        for name in ("src", "assets", "vendor"):
            shutil.copytree(ROOT / name, clean / name, ignore=shutil.ignore_patterns(".DS_Store"))
        shutil.copyfile(ROOT / "build.py", clean / "build.py")
        subprocess.run([sys.executable, "build.py"], cwd=clean, check=True)

        expected, current = files(clean), files(ROOT)
        stale = expected ^ current
        stale.update(p for p in expected & current
                     if not filecmp.cmp(clean / p, ROOT / p, shallow=False))
        if stale:
            for path in sorted(stale):
                reason = "unexpected" if path not in expected else "missing" if path not in current else "different"
                print(f"{path} ({reason})", file=sys.stderr)
            sys.exit("Check the files above and run python3 build.py to refresh the packaged games.")
        print(f"All {len(expected)} packaged files match a clean build.")


if __name__ == "__main__":
    main()
