#!/bin/sh
# Trusted local modules only. Separate child process, bounded resources, no sandbox.
set -eu
cd "$(dirname "$0")"
# Limit virtual memory to 256 MiB and CPU time to 15 seconds (Linux shell).
ulimit -v 262144
ulimit -t 15
exec timeout -k 1s 20s ./chess "$@"
