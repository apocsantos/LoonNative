"""Independent published perft fixtures and cross-variant search checks."""
import subprocess, pathlib
START='rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1'
KIWI='r3k2r/p1ppqpb1/bn2pnp1/3PN3/1p2P3/2N2Q1p/PPPBBPPP/R3K2R w KQkq - 0 1'
END='8/2p5/3p4/KP5r/1R3p1k/8/4P1P1/8 w - - 0 1'
def run(v,mode,d,fen):
 return subprocess.check_output(['./chess',v,mode,str(d),fen],text=True).strip().split(',')
if __name__=='__main__':
 count=0
 for fen,expected in [(START,[20,400,8902,197281]),(KIWI,[48,2039,97862]),(END,[14,191,2812,43238])]:
  for d,n in enumerate(expected,1):
   for v in ['base','ab']:
    assert int(run(v,'perft',d,fen)[0])==n;count+=1
 for fen in [START,KIWI,END]:
  for d in [1,2,3]:
   assert run('base','search',d,fen)[1:3]==run('ab','search',d,fen)[1:3];count+=1
 for fen in ['bad','8/8/8/8/8/8/8/8 w - -','8/8/8/8/8/8/8/K6k w - z9']:
  assert subprocess.run(['./chess','ab','search','1',fen],capture_output=True).returncode!=0;count+=1
 for args in [['missing','search','1',START],['ab','search','6',START]]:
  assert subprocess.run(['./chess',*args],capture_output=True).returncode!=0;count+=1
 print(f'{count}/{count} checks passed')
