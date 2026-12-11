"""Functional equivalence and failure checks; no claim of exhaustive proof."""
import subprocess, pathlib, os
root=pathlib.Path(__file__).resolve().parent
def run(v,d):
    return subprocess.run(['./worker',v,str(d)],cwd=root,capture_output=True,text=True,timeout=30)
for d in range(1,6):
    a,b=run('base',d),run('cache',d)
    assert a.returncode==b.returncode==0
    assert a.stdout.split(',')[2]==b.stdout.split(',')[2]
    print(f'PASS depth {d}: equal score {a.stdout.split(",")[2]}')
for v,d in [('bad',1),('base',0),('cache',6)]:
    assert run(v,d).returncode==2
    print(f'PASS invalid {v}/{d}')
p=root/'libcache.so'; q=root/'libcache.so.off'
try:
    p.rename(q)
    assert run('cache',2).returncode==4
    assert run('base',2).returncode==0
    print('PASS missing optional module: base remains available')
finally:
    if q.exists(): q.rename(p)
print('9 checks passed')
