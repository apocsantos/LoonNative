"""Isolated functional and crash tests; no production files touched."""
from pathlib import Path
import tempfile, shutil, subprocess, os
root = Path(__file__).resolve().parent
with tempfile.TemporaryDirectory() as d:
    p=Path(d)
    for f in ('ese','ese-test','sum.so','peak.so'): shutil.copy2(root/f,p/f)
    def run(data, exe='ese', env=None):
        return subprocess.run([str(p/exe)],input=data,text=True,cwd=p,capture_output=True,env=env)
    def check(name, condition):
        assert condition, name
        print('PASS',name)
    r=run('sum 1 2 3\npeak -9 -2 -5\nsum 2147483647 2147483647\n')
    check('equivalent arithmetic',r.returncode==0 and r.stdout=='OK 6\nOK -2\nOK 4294967294\n')
    check('committed state',(p/'state.txt').read_text()=='ESE1 4294967294\n')
    r=run('sum 2147483648\nsum\nunknown 1\nsum 1x\n'+'sum '+'1 '*4097+'\n')
    check('bounded malformed input',r.stdout=='ERR input\n'*5)
    (p/'peak.so').unlink()
    r=run('peak 1\nsum 7\n')
    check('optional module failure',r.stdout=='ERR module\nOK 7\n')
    r=run('sum 8\n','ese-test',dict(os.environ,ESE_INTERRUPT='1'))
    check('interrupted transaction',r.returncode==77 and (p/'state.txt').read_text()=='ESE1 7\n')
    r=run('sum 9\n')
    check('restart and new commit',r.stdout=='OK 9\n' and (p/'state.txt').read_text()=='ESE1 9\n')
    (p/'sum.so').unlink()
    check('required module fail closed',run('sum 1\n').returncode==2)
