"""Test worker failure and recovery without executing untrusted code."""
from test import START
from supervisor import recover, search, ROOT
from unittest.mock import patch
import subprocess

assert search('root', 2, START) is not None
assert search('root', 2, 'invalid') is None
assert search('base', 4, START, timeout=0.00001) is None
# Missing optional library: restore it even if the assertion fails.
lib = ROOT/'libbitboard.so'
backup = ROOT/'libbitboard.so.test-backup'
lib.rename(backup)
try:
    result, fallback = recover('bitboard', 2, START)
    assert result is not None and fallback
finally:
    backup.rename(lib)
with patch('supervisor.search', return_value=None):
    assert recover('bitboard', 2, START) == (None, True)
print('5/5 supervisor checks passed')
