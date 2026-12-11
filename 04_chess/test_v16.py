"""Validate hybrid bitboards against independent published perft fixtures and root search."""
from test import run, START, KIWI, END
import subprocess
count=0
for fen, expected in [(START,[20,400,8902,197281]),(KIWI,[48,2039,97862]),(END,[14,191,2812,43238])]:
    for depth, nodes in enumerate(expected,1):
        assert int(run('bitboard','perft',depth,fen)[0]) == nodes
        count += 1
    for depth in range(1,5):
        assert run('bitboard','search',depth,fen)[:3] == run('root','search',depth,fen)[:3]
        count += 1
for fen in ['bad','8/8/8/8/8/8/8/K6k w K - 0 1','8/8/8/8/8/8/8/K6k w - e6 0 1']:
    assert subprocess.run(['./chess','bitboard','search','1',fen],capture_output=True).returncode != 0
    count += 1
print(f'{count}/{count} v1.6 checks passed')
