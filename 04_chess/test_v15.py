"""Regression and tactical checks. Run after build.sh from this directory."""
from test import run, START, KIWI, END
import subprocess
count=0
for fen in (START,KIWI,END):
 for depth in range(1,5):
  assert run('root','search',depth,fen)[1:3]==run('ab','search',depth,fen)[1:3];count+=1
 for variant in ('root','tactical','positional'):
  assert run(variant,'perft',3,fen)[0]==run('base','perft',3,fen)[0];count+=1
  p=subprocess.run(['./chess',variant,'iter','8',fen,'80'],capture_output=True,text=True,timeout=3)
  assert p.returncode==0 and 1<=int(p.stderr.strip().split('=')[-1])<=8;count+=1
# White rook can take an undefended black queen. Both evaluation policies must find it.
fen='7k/8/8/8/8/8/q7/R5K1 w - - 0 1'
for variant in ('root','tactical','positional'):
 assert run(variant,'search',1,fen)[2]=='a1a2';count+=1
# Terminal states: black is mated or stalemated respectively.
for fen,score in [('7k/6Q1/6K1/8/8/8/8/8 b - - 0 1',-30000),('7k/5Q2/6K1/8/8/8/8/8 b - - 0 1',0)]:
 for variant in ('root','tactical','positional'):
  r=run(variant,'search',2,fen);assert int(r[1])==score and not r[2] and int(r[0])==1;count+=1
print(f'{count}/{count} v1.5 checks passed')
