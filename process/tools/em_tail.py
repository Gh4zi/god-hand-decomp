#!/usr/bin/env python3
"""A draft without joined ends: each jump to a short piece of code that leads to the end of the function gets its own copy of it, then m2c
writes `if (..) { ..; return 1; }` where it writes `goto` otherwise. For large functions of cEm00 with many exits.

    tools/dk.sh python3 process/tools/em_tail.py 0x262aa8 [LIMIT]      scratch/d/262AA8.v, the short form of em_flat.py; LIMIT: instructions of a copy (14)
"""
import os,re,sys
JR=('jr',)
BR=re.compile(r'^(b|beq|bne|beqz|bnez|blez|bgtz|bltz|bgez|bc1t|bc1f|beql|bnel|beqzl|bnezl|blezl|bgtzl|bltzl|bgezl|bc1tl|bc1fl)$')
def dup(text,LIM=30):
    lines=text.split('\n')
    a=next(i for i,l in enumerate(lines) if l.startswith('glabel')); z=next(i for i,l in enumerate(lines) if l.startswith('endlabel'))
    I=[]; lab=[]           # [labels, op, args]
    for l in lines[a+1:z]:
        m=re.match(r'^/\* \w+ \w+ \w+ \*/\s+(\S+)\s*(.*?)\s*$',l)
        if m: I.append([lab,m.group(1),m.group(2)]); lab=[]
        elif l.strip(): lab=lab+[l.replace('jlabel','').strip(' :')]
    at={x:i for i,c in enumerate(I) for x in c[0]}
    tabled=set(re.findall(r'\.word (\.L\w+)',text))
    refs={}
    def tgt(c): return c[2].split(',')[-1].strip() if BR.match(c[1]) else None
    for c in I:
        t=tgt(c)
        if t: refs[t]=refs.get(t,0)+1
    # epilogue start
    ep=max(i for i,c in enumerate(I) if c[1]=='jr' and c[2]=='$ra')
    e0=ep
    while I[e0-1][1] in('lq','ld','lwc1') and '($sp)' in I[e0-1][2]: e0-=1
    memo={}
    def size(i,lim,seen=()):
        """instructions of the tree from i until the end; None: too big"""
        n=0
        while True:
            if n>lim or i in seen: return None
            if e0<=i<=ep: return n
            c=I[i]
            if c[1]=='jr': return None
            seen=seen+(i,)
            t=tgt(c); n+=1
            if t:
                if c[1]=='b':
                    n+=1; i=at[t]; continue
                s=size(at[t],lim-n,seen)
                if s is None: return None
                n+=s+1; i+=2; continue
            i+=1
    sz={x:size(at[x],LIM) for x in at}
    k=[0]; out=[]; later=[]
    def ins(op,ar,slot=0): return '/* 000000 000000 00000000 */  %s%-11s %s'%(' '*slot,op,ar)
    def fresh():
        k[0]+=1; return '.LD%07X'%k[0]
    def tree(i):
        """a copy of the tree from i"""
        o=[]; q=[]
        while True:
            if e0<=i<=ep: o+=[ins('jr','$ra'),ins('nop','',1)]; break
            c=I[i]; t=tgt(c)
            if t:
                sl=ins(I[i+1][1],I[i+1][2],1)
                if c[1]=='b':
                    if I[i+1][1]!='nop': o.append(ins(I[i+1][1],I[i+1][2]))
                    i=at[t]; continue
                f=fresh(); o+=[ins(c[1],', '.join([x.strip() for x in c[2].split(',')][:-1]+[f])),sl]; q.append((f,at[t])); i+=2; continue
            o.append(ins(c[1],c[2])); 
            if c[1] in('jal','jalr'): o.append(ins(I[i+1][1],I[i+1][2],1)); i+=2; continue
            i+=1
        for f,j in q: o+=[f+':']+tree(j)
        return o
    i=0; n=len(I); done=0
    live=True; done_t=set()
    while i<n:
        c=I[i]
        l=[x for x in c[0]]
        small=[x for x in l if sz.get(x) is not None]
        if small and i!=e0:
            if live: out+=tree(i)
            live=False
            for x in l:
                if x in tabled: out+=['jlabel '+x]+tree(i)
            # skip to the next label
            i+=1
            while i<n and not I[i][0]: i+=1
            # the rest of the small tree after an inner branch without label belongs to it
            continue
        if l: live=True; out+=[('jlabel %s' if x in tabled else '%s:')%x for x in l]
        if not live: i+=1; continue
        t=tgt(c)
        if t and sz.get(t) is not None:
            if c[1]=='b':
                if I[i+1][1]!='nop': out.append(ins(I[i+1][1],I[i+1][2]))
                out+=tree(at[t]); live=False; i+=2; continue
            f=fresh(); out+=[ins(c[1],', '.join([x.strip() for x in c[2].split(',')][:-1]+[f])),ins(I[i+1][1],I[i+1][2],1)]
            later+=[f+':']+tree(at[t]); i+=2; continue
        out.append(ins(c[1],c[2]))
        if t or c[1] in('jr','jal','jalr'):
            out.append(ins(I[i+1][1],I[i+1][2],1)); i+=2
            if c[1] in('b','jr'): live=False
            continue
        i+=1
    out+=later
    return '\n'.join(lines[:a+1]+out+lines[z:])

def main():
    import subprocess
    sys.path[:0]=['tools','process/tools']
    import funcasm as F, image as im, switches
    a=sys.argv[1]; lim=int(sys.argv[2]) if len(sys.argv)>2 else 14; k=a[2:].upper()
    old=switches.rewrite; asm=[]
    def rw(t,v=False): asm.append(dup(old(t,v),lim)); return asm[-1]
    switches.rewrite=rw
    f=im.find('main:'+a); img=im.load(f.image); text,_=F.draft_end(img,f,F.draft_start(img,f))
    s0=open('process/tools/em_draft.py').read(); g={'__name__':'em_draft'}; sys.argv=['x']
    exec(s0[:s0.index('    from concurrent.futures')].rsplit('\n',2)[0] if s0.rfind('\nif __name__')<0 else s0[:s0.rfind('\nif __name__')],g)
    t='\n'+g['bases'](text,re.sub(r'^/\* \w+ \w+ \w+ \*/ {2}','    ',asm[-1],flags=re.M))
    t=re.sub(r'^( *)return ([01]);',r'\1return RR\2();',t,flags=re.M)
    m=re.search(r'^[\w ?]+\**func_\w+\([^;]*\{',t,re.M); t=t[m.start() if m else 0:]
    import em_post as P
    t=P.callnames(g['conv'](g['late0'](t)))
    os.makedirs('scratch/d',exist_ok=True); o='scratch/d/%s.t'%k; open(o,'w').write(t)
    subprocess.run([sys.executable,'process/tools/em_flat.py',o,'scratch/d/%s.v'%k],check=True)
    print('scratch/d/%s.v'%k,len(t.split('\n')),'lines before the short form')
if __name__=='__main__': main()
