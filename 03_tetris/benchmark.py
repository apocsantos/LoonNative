"""Build-time tool only: verify scores, benchmark total module lifecycle,
record raw results, select variant by median latency under equal semantics."""
import csv, json, statistics, subprocess
from pathlib import Path
ROOT = Path(__file__).resolve().parent
rows=[]
for depth in range(1,6):
    for repetition in range(3):
        pair=[]
        for variant in ('base','cache') if repetition%2==0 else ('cache','base'):
            out=subprocess.check_output(['./worker',variant,str(depth)],cwd=ROOT,text=True,timeout=30)
            v,d,s,n,h,c,l,u=out.strip().split(',')
            row=dict(variant=v,depth=int(d),score=int(s),nodes=int(n),hits=int(h),compute_s=float(c),load_s=float(l),unload_s=float(u),repeat=repetition)
            rows.append(row);pair.append(row)
        assert pair[0]['score']==pair[1]['score'], 'semantic mismatch'
with (ROOT/'results.csv').open('w',newline='') as f:
    w=csv.DictWriter(f,fieldnames=rows[0]);w.writeheader();w.writerows(rows)
policy={}
for d in range(1,6):
    med={v:statistics.median(r['compute_s']+r['load_s']+r['unload_s'] for r in rows if r['variant']==v and r['depth']==d) for v in ('base','cache')}
    policy[d]={'winner':min(med,key=med.get),'median_lifecycle_s':med}
(ROOT/'policy.json').write_text(json.dumps(policy,indent=2)+'\n')
print(json.dumps(policy,indent=2))
