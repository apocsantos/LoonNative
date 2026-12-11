"""Offline build policy: profile representative commands, generate C header.
Frequency alone is a demo heuristic, not evidence of optimum residency."""
from pathlib import Path
from collections import Counter
import subprocess, os
root = Path(__file__).resolve().parent
os.chdir(root)
counts = Counter(line.split()[0] for line in Path('workload.txt').read_text().splitlines() if line.strip())
hot = int(counts['sum'] >= 2 and counts['sum'] > counts['peak'])
Path('policy.h').write_text(f'#define SUM_HOT {hot}\n')
def run(*args): subprocess.run(args, check=True)
run('cc','-O2','-Wall','-Wextra','-fPIC','-shared','sum.c','-o','sum.so')
run('c++','-O2','-Wall','-Wextra','-fPIC','-shared','peak.cpp','-o','peak.so')
for name,flags in [('ese',[]),('ese-test',['-DESE_TEST'])]:
    run('cc','-O2','-Wall','-Wextra',*flags,'host.c','-ldl','-o',name)
print('Profile:',dict(counts),'SUM_HOT:',hot)
