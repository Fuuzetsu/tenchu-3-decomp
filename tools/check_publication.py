"""Check staged Git objects and optionally every reachable revision for private inputs."""

import argparse
from pathlib import Path, PurePosixPath
import subprocess
import sys

ROOT = Path(__file__).resolve().parents[1]
PRIVATE_DIRS = set(
    """
.agents .aws .build .codex .codex-attachments .direnv .ruff_cache .ssh __pycache__
assets bios build captures discs disks original private scratch
""".split()
)
PRIVATE_SUFFIXES = set(
    """
.7z .asm .bin .cam .chd .con .cue .dat .dds .dll .dmp .elf .exe .gz .hcm
.img .iso .k2v .key .lib .map .msh .o .obj .pdb .pem .png .pyc .rar .rom .sav
.smp .state .tar .tcd .wav .xbe .xiso .xmv .xpr .zip
""".split()
)


def forbidden_path(name):
    path = PurePosixPath(name.lower())
    return (
        any(part in PRIVATE_DIRS for part in path.parts[:-1])
        or path.suffix in PRIVATE_SUFFIXES
        or path.name in {".env", "id_rsa", "id_ed25519", "default_xbe_dump.txt"}
        or path.name.startswith(".env.")
        or any(ord(ch) < 32 or ch == "\\" for ch in name)
    )


def git(root, *args):
    return subprocess.check_output(["git", *args], cwd=root)


def files(root, history):
    for row in git(root, "ls-files", "--stage", "-z").split(b"\0"):
        if row:
            info, path = row.split(b"\t", 1)
            mode, oid, stage = info.split()
            if stage != b"0":
                raise ValueError("unresolved Git index entry")
            yield path, mode, oid
    if not history:
        return
    if git(root, "rev-parse", "--is-shallow-repository").strip() != b"false":
        raise ValueError("a full checkout is required for --history")
    # Inspect each path, even if its contents were already seen under
    # another name. Compare merges to each parent and treat renames as adds.
    changes = git(
        root,
        "log",
        "--all",
        "--full-history",
        "-m",
        "--no-renames",
        "--format=",
        "--raw",
        "--no-abbrev",
        "--diff-filter=AMT",
        "-z",
    )
    records = iter(changes.split(b"\0"))
    for row in records:
        if row:
            _, mode, _, oid, _ = row.split()
            yield next(records), mode, oid


def audit(root=ROOT, history=False):
    objects = {}
    errors = set()
    for raw_path, mode, oid in files(root, history):
        path = raw_path.decode("utf-8")
        if mode not in (b"100644", b"100755"):
            errors.add(f"{path}: non-regular file")
            continue
        if forbidden_path(path):
            errors.add(f"{path}: private or generated path")
        objects.setdefault(oid, path)
    # Read the exact index and historical blobs, never the local game files.
    with subprocess.Popen(
        ["git", "cat-file", "--batch"],
        cwd=root,
        stdin=subprocess.PIPE,
        stdout=subprocess.PIPE,
    ) as proc:
        for oid, path in objects.items():
            proc.stdin.write(oid + b"\n")
            proc.stdin.flush()
            actual, kind, size = proc.stdout.readline().split()
            if actual != oid or kind != b"blob":
                raise ValueError(f"{path}: unexpected Git object")
            data = proc.stdout.read(int(size))
            if proc.stdout.read(1) != b"\n":
                raise ValueError(f"{path}: truncated Git object")
            try:
                data.decode("utf-8")
                binary = b"\0" in data
            except UnicodeDecodeError:
                binary = True
            if binary:
                errors.add(f"{path}: binary or non-UTF-8 ({oid[:12].decode()})")
        proc.stdin.close()
        if proc.wait():
            raise ValueError("git cat-file failed")
    return len(objects), sorted(errors)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument(
        "--history", action="store_true", help="include all reachable commits"
    )
    args = parser.parse_args()
    count, errors = audit(history=args.history)
    if errors:
        sys.exit("\n".join(errors))
    print(
        f"Checked {count:,} unique Git blobs for private paths and non-text contents."
    )


if __name__ == "__main__":
    main()
