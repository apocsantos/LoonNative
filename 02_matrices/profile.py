"""Offline policy generation; no profiling runtime in released host."""
import csv, statistics, json
from collections import defaultdict
from pathlib import Path
p=Path(__file__).parent
rows=list(csv.DictReader((p/'results.csv').open()))
policy={}
for n in sorted({int(r['n']) for r in rows}):
    groups=defaultdict(list)
    for r in rows:
        if int(r['n'])==n: groups[r['variant']].append(r)
    assert len({r['hash'] for g in groups.values() for r in g})==1
    costs={v:statistics.median(float(r['seconds']) for r in g) for v,g in groups.items()}
    cold={v:costs[v]+float(g[0]['load_seconds']) for v,g in groups.items()}
    policy[n]={'resident':min(costs,key=costs.get),'one_task':min(cold,key=cold.get),'kernel_seconds':costs,'cold_estimate_seconds':cold}
(p/'policy.json').write_text(json.dumps(policy,indent=2)+'\n')
