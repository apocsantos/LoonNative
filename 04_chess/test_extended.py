"""Cross-variant regression, malformed FEN and deadline completion checks."""
import subprocess
from test import run,START,KIWI,END
n=0
for fen in [START,KIWI,END]:
 for d in [1,2,3,4]:
  expected=run('ab','search',d,fen)[1:3]
  for v in ['tt','mask']:
   assert run(v,'search',d,fen)[1:3]==expected;n+=1
 for v in ['tt','mask']:
  assert run(v,'perft',3,fen)[0]==run('base','perft',3,fen)[0];n+=1
for fen in [START+' junk',START.rsplit(' ',1)[0],START.rsplit(' ',1)[0]+' 0','8/8/8/8/8/8/8/K6k w K - 0 1','8/8/8/8/8/8/8/Kk6 w - - 0 1']:
 assert subprocess.run(['./chess','ab','search','1',fen],capture_output=True).returncode!=0;n+=1
for v in ['ab','tt','mask']:
 p=subprocess.run(['./chess',v,'iter','8',START,'100'],capture_output=True,text=True,timeout=3);assert p.returncode==0,p.stderr
 d=int(p.stderr.strip().split('=')[-1]);assert 1<=d<=8
 if d<=5: assert p.stdout.strip().split(',')[1:3]==run(v,'search',d,START)[1:3]
 n+=1
print(f'{n}/{n} extended checks passed')
