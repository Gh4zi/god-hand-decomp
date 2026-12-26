#!/usr/bin/env python3
"""The vector operations of a function in words: which member or place in the stack is added, scaled, copied.

    tools/dk.sh python3 process/tools/em_vec.py 0x2294e0 ...
v30 is 0x30 of the stack, {..} a number. m2c loses these instructions (`*R..`, `SCALAR` in a draft); a pair `v60 = v70 * {n}; v50 = v60` is one operator.
"""
import re,sys,subprocess,os
sys.path.insert(0,'process/tools')
from em_draft import off
def nm(b,o):
    if b=='this':
        return off.get(('v',o)) or off.get(o) or 'this+%X'%o
    if b=='sp': return 'v%X'%o
    if o==0xF0: return b+'->m_pPos'
    if o==0 : return '*m_pPos' if b=='this+F0' else '*'+b
    if o==0x10 and '()' in b: return b+'->m_Mtx'
    if o>=0xF0 and b=='*this+F0': return 'm_pPos->%X'%o
    return '%s->%X'%(b,o)
def run(a):
    a=a.replace('0x','').upper(); text=subprocess.run(['python3','tools/funcasm.py','0x'+a,'--no-data'],stdout=subprocess.PIPE,env=dict(os.environ,CAP='0')).stdout.decode()
    print('==',a); reg={'sp':('sp',0)}; self=None; vf={}; f={}
    for l in text.split('\n'):
        l=l.strip()
        m=re.match(r'\.L(\w+):',l)
        if m: continue
        note=re.search(r'# (.*)',l); note=note.group(1) if note else ''
        l=re.sub(r'\s*#.*','',l); p=re.split(r'[\s,]+',l)
        op=p[0]; q=[x.strip('$') for x in p[1:]]
        def mem(x):
            m=re.match(r'(-?0x\w+|0|%lo[^$]*\))?\(\$?(\w+)\)',x); g1=m.group(1) or '0'; o=0 if g1[0]=='%' else int(g1,16); b=reg.get(m.group(2),(m.group(2),0))
            return b,o
        def E(x):
            b,o=mem(x); return nm(b[0],b[1]+o)
        if op=='daddu' and q[2]=='zero':
            if q[1]=='a0' and self is None and q[0][0]=='s': self=q[0]; reg[q[0]]=('this',0)
            else: reg[q[0]]=reg.get(q[1],(q[1],0))
        elif op=='addiu' and q[0]=='sp': pass
        elif op=='addiu' and q[1]!='zero':
            b=reg.get(q[1],(q[1],0)); reg[q[0]]=(b[0],b[1]+int(q[2],16)) if re.match(r'-?0x',q[2]) else ('data',0)
        elif op in('lw','lui','li','lbu','lh','lhu','addu','andi','ori'):
            if op=='lw' and '(' in q[1]: 
                b,o=mem(q[1]); reg[q[0]]=(nm(b[0],b[1]+o),0)
                if b[0]=='sp': pass
            else: reg[q[0]]=(note or l,0)
        elif op=='lwc1': f[q[0]]=E(q[1]) if '(' in q[1] else '?'
        elif op=='mtc1': f[q[1]]=note or q[0]
        elif op in('mul.s','sub.s','add.s','div.s'): f[q[0]]='(%s %s %s)'%(f.get(q[1]),{'m':'*','s':'-','a':'+','d':'/'}[op[0]],f.get(q[2]))
        elif op=='mov.s': f[q[0]]=f.get(q[1])
        elif op=='jal' or op=='jalr':
            f['f0']=q[0].split('__')[0]+'()'; reg['v0']=(f['f0'],0)
            for k in('a0','a1','a2','a3','v1','t0'): pass
        elif op=='lqc2' : vf[q[0]]=E(q[1])
        elif op=='mfc1': t0=f.get(q[1])
        elif op.startswith('qmtc2'): vf[q[1]]='{%s}'%t0
        elif op[:4] in('vadd','vsub','vmul'):
            vf[q[0]]='%s %s %s'%(vf.get(q[1]),{'a':'+','s':'-','m':'*'}[op[1]],vf.get(q[2].rstrip('xyzw'),q[2]))
        elif op=='sqc2':
            d=E(q[1]); s=vf.get(q[0],'{0,0,0,1}' if q[0]=='vf0' else q[0])
            if d!=s: print('  ',d,'=',s)
            if q[0]!='vf0': vf[q[0]]=d
        elif op=='sqrt.s': f[q[0]]='sqrt(%s)'%f.get(q[-1]); print('   sqrt',f[q[0]])
for a in sys.argv[1:]: run(a)
