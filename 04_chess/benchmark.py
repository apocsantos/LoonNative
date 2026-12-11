"""Wall-clock time includes dynamic loading/unloading; not energy measurement."""
import csv,statistics
from test import run,START,KIWI,END
with open('results.csv','w') as f:
 w=csv.writer(f);w.writerow(['position','depth','variant','nodes','score','move','median_ms','runs_ms'])
 for name,fen,d in [('start',START,3),('start',START,4),('kiwipete',KIWI,3),('endgame',END,4)]:
  pair=[]
  for v in ['base','ab']:
   rows=[run(v,'search',d,fen) for _ in range(3)]
   assert all(r[:3]==rows[0][:3] for r in rows)
   n,s,m,_=rows[0];times=[float(r[3]) for r in rows];w.writerow([name,d,v,n,s,m,statistics.median(times),';'.join(map(str,times))]);f.flush();pair.append((s,m))
  assert pair[0]==pair[1]
