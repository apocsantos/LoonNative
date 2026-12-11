"""Optional Linux process supervisor. NOT a sandbox or module authenticator.
An interrupted search has no persistent state; retry with a known baseline.
This Python tool is optional; the native host does not require Python.
"""
import argparse
import pathlib
import resource
import subprocess
import sys

ROOT = pathlib.Path(__file__).resolve().parent


def limits():
    # Bound virtual memory, CPU time and core dumps before exec.
    resource.setrlimit(resource.RLIMIT_AS, (256 << 20, 256 << 20))
    resource.setrlimit(resource.RLIMIT_CPU, (2, 3))
    resource.setrlimit(resource.RLIMIT_CORE, (0, 0))


def search(variant, depth, fen, timeout=1.0):
    """Return a validated result, or None on worker failure. No shell involved."""
    try:
        p = subprocess.run([str(ROOT/'chess'), variant, 'search', str(depth), fen],
                           cwd=ROOT, capture_output=True, text=True,
                           timeout=timeout, preexec_fn=limits)
        fields = p.stdout.strip().split(',')
        if p.returncode or len(fields) != 4:
            return None
        nodes, score, move, elapsed = fields
        import re, math
        if int(nodes) < 1 or not -32000 <= int(score) <= 32000:
            return None
        if move and not re.fullmatch(r'[a-h][1-8][a-h][1-8][qrbn]?', move):
            return None
        if not math.isfinite(float(elapsed)) or float(elapsed) < 0:
            return None
        return p.stdout.strip()
    except (OSError, ValueError, subprocess.SubprocessError):
        return None


def recover(variant, depth, fen):
    # Retry only equivalent material-search variants; do not silently change
    # the evaluation objective of the tactical/positional engines.
    if variant not in {'auto','base','ab','tt','mask','root','bitboard'}:
        raise ValueError('unsupported recovery variant')
    result = search(variant, depth, fen)
    if result is not None:
        return result, False
    if variant == 'root':
        return None, False
    return search('root', depth, fen), True

if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('variant')
    parser.add_argument('depth', type=int, choices=range(1,6))
    parser.add_argument('fen')
    args = parser.parse_args()
    try:
        result, fallback = recover(args.variant, args.depth, args.fen)
    except ValueError as exc:
        parser.error(str(exc))
    if result is None:
        sys.exit('no verified worker response')
    if fallback:
        print('fallback=root', file=sys.stderr)
    print(result)
