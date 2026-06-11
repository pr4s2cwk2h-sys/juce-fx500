#!/usr/bin/env bash
set -euo pipefail

usage() {
    echo "Usage: $0 [tag]" >&2
}

if [[ $# -gt 1 ]]; then
    usage
    exit 2
fi

script_dir="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
ps_script="$(wslpath -w "$script_dir/build_windows_from_wsl.ps1")"

if [[ $# -eq 1 ]]; then
    powershell.exe -NoProfile -ExecutionPolicy Bypass -File "$ps_script" -Tag "$1"
else
    powershell.exe -NoProfile -ExecutionPolicy Bypass -File "$ps_script"
fi
