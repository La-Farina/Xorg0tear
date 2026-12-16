#!/usr/bin/env bash
set -euo pipefail

PID="${1:-$(pgrep -n -x Xorg)}"

echo "Xorg0tear benchmark"
echo "Executable: $(readlink "/proc/$PID/exe")"

awk '
/^(Rss|Pss|Pss_Anon|Pss_File|Private_Clean|Private_Dirty|Swap):/ {
    printf "%-16s %8.2f MiB\n", $1, $2/1024
}' "/proc/$PID/smaps_rollup"

echo
echo "LLVM runtime:"

if grep -q libLLVM "/proc/$PID/maps"; then
    echo "Loaded"
else
    echo "Not loaded"
fi

echo
echo "CPU samples:"

top -b -d 1 -n 5 -p "$PID" |
    awk -v pid="$PID" '$1 == pid'
