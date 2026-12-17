#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$(readlink -f "$0")")"

# In an unpacked release Nix cannot use Git to filter private inputs.
# Only the two files defining the environment belong in the Nix store.
shell_dir=$(mktemp -d)
trap 'unlink "$shell_dir/flake.nix"; unlink "$shell_dir/flake.lock"; rmdir "$shell_dir"' EXIT
cp flake.nix flake.lock "$shell_dir/"
nix --extra-experimental-features 'nix-command flakes' develop "path:$shell_dir" --no-write-lock-file --command "$@"
