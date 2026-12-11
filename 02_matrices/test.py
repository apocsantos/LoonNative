"""Compare deterministic checksums across three variants and reject invalid CLI inputs.
Not a full element-by-element oracle or adversarial test suite."""
import subprocess, pathlib, csv
p=pathlib.Path(__file__).parent
for n in (1,7,64):
    hashes=[]
    for v in ('c','f','l'):
        s=subprocess.check_output([str(p/'host'),v,str(n),'2'],cwd=p,text=True)
        hashes.extend(x.split(',')[-1] for x in s.splitlines())
    assert len(set(hashes))==1
    print('PASS matching results n=',n)
for v,n,r in [('x','4','1'),('c','0','1'),('c','2049','1'),('c','4','0')]:
    assert subprocess.run([str(p/'host'),v,n,r],cwd=p).returncode==2
    print('PASS invalid input',v,n,r)
