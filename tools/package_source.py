"""Package the committed source tree and write its SHA-256 checksum."""

import gzip
from hashlib import sha256
from io import BytesIO
from pathlib import PurePosixPath
import subprocess
import sys
import tarfile

from check_publication import ROOT, audit, forbidden_path, git


def source_archive(root, commit):
    """Never walk the working directory, which may contain the user's disc."""
    prefix = f"tenchu-3-decomp-{commit[:12]}"
    raw = git(root, "archive", "--format=tar", f"--prefix={prefix}/", commit)
    with tarfile.open(fileobj=BytesIO(raw), mode="r:") as archive:
        for item in archive:
            name = PurePosixPath(item.name).relative_to(prefix)
            if ".." in name.parts or not (item.isdir() or item.isfile()):
                raise ValueError(f"unexpected archive entry {name}")
            if item.isfile() and forbidden_path(str(name)):
                raise ValueError(f"unexpected private path {name}")
    return f"{prefix}.tar.gz", gzip.compress(raw, compresslevel=9, mtime=0)


def main():
    commit = git(ROOT, "rev-parse", "HEAD").decode().strip()
    _, errors = audit(history=True)
    if errors:
        sys.exit("\n".join(errors))
    subprocess.run(
        ["gitleaks", "git", ".", "--log-opts=--all", "--redact", "--no-banner"],
        cwd=ROOT,
        check=True,
    )
    name, data = source_archive(ROOT, commit)
    output = ROOT / ".build/release"
    output.mkdir(parents=True, exist_ok=True)
    checksum = f"{sha256(data).hexdigest()}  {name}\n"
    (output / name).write_bytes(data)
    (output / (name + ".sha256")).write_text(checksum)
    print(f"Packaged HEAD {commit} in {output}")
    print(checksum, end="")


if __name__ == "__main__":
    try:
        main()
    except (OSError, ValueError, subprocess.CalledProcessError) as error:
        sys.exit(str(error))
