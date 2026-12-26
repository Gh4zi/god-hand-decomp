"""A function in short lines, with the vector instructions of cVec as one operation each (INIT, COPY, a = b sub c).

    tools/dk.sh python3 process/tools/vasm.py FUNC [FUNC ...]      FUNC: the mangled name or func_XXXXXXXX
"""
import glob
import re
import subprocess
import sys

def norm(l): return re.sub(r'\s+',' ',l.strip())
def run(t):
    L=[norm(x) for x in t.split('\n') if x.strip()]
    s='\n'.join(L)+'\n'
    A=r'(\S+?)'
    R=[(r'sqc2 \$vf0, (\S+)\n',r'INIT \1\n'),
     (r'lqc2 \$vf4, (\S+)\nlqc2 \$vf5, (\S+)\nv(add|sub|mul)\.xyz \$vf4, \$vf4, \$vf5\nsqc2 \$vf4, (\S+)\n',r'\4 = \1 \3 \2\n'),
     (r'lqc2 \$vf4, (\S+)\nsqc2 \$vf4, (\S+)\n',r'COPY \2 = \1\n'),
     (r'mfc1 (\S+), (\S+)\n(?:nop\n)?qmtc2(?:\.ni)? \1, \$vf(\d)\n',r'vf\3 = \2\n'),
     (r'sq \$s\d, \S+\n|sd \$ra, \S+\n|swc1 \$f2\d, \S+\(\$sp\)\n(?=swc1|\w)|lq \$\w+, \S+\(\$sp\)\n|ld \$ra, \S+\n',''),
     (r'\$(?=[a-z])',''),(r'daddu (\w+), (\w+), zero',r'\1 = \2'),(r'0x0\(',r'('),(r'^nop\n','')]
    s0=s
    for a,b in R: s=re.sub(a,b,s,flags=re.M)
    s=s.replace('swc1','swc1')
    return s
for f in sys.argv[1:]:
    o=subprocess.run(['python3','tools/funcasm.py',f],capture_output=True,text=True).stdout
    print('=====',f); 
    m=re.search(r'left out: (\S+?)\]',o)
    if m: o=open(m.group(1)).read()
    # two instrs per line join
    out=run(o).split('\n'); w=0; line=''
    for x in out:
        if len(line)+len(x)>170 or x.startswith('.L') or re.match(r'(b|jal|j) ?|b\w+ ',x) and 0:
            print(line); line=''
        line+=(' ; ' if line else '')+x
    print(line)
