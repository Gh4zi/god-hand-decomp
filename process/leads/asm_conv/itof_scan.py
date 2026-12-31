# Places of mtc1; cvt.s.w in all images, open and finished functions; tools/dk.sh python3 process/leads/asm_conv/itof_scan.py 60
import sys,re,glob,os
sys.path.insert(0,'tools')
import image,given
opn=set()
for p in glob.glob('src/**/*.cpp',recursive=True):
    m=os.path.basename(p)[:-4] if '/modules/' in p else 'main'
    for n in re.findall(r'^INCLUDE_ASM\((\w+)\)',open(p,encoding='utf8',errors='replace').read(),re.M): opn.add(n)
ev=given.every()
B={1,4,5,6,7,20,21,22,23,2,3}
def isbr(w):
    o=w>>26
    return o in B or (o==0 and (w&63) in(8,9)) or (o==17 and ((w>>21)&31)==8) or (o==18 and ((w>>21)&31)==8)
rows=[];tot={'open':0,'done':0};fn={'open':set(),'done':set()}
inter={'open':[],'done':[]};grp={'open':[],'done':[]}
rel=[]
for n in image.names():
    I=image.load(n)
    for f in I.funcs:
        nm=ev.get(n,{}).get(f.addr,f.name)
        st='open' if (nm in opn or f.name in opn) else 'done'
        W=[I.word(a) for a in range(f.addr,f.addr+f.size,4)]
        # leaders
        lead=set()
        for i,w in enumerate(W):
            if isbr(w):
                lead.add(i+2)
                o=w>>26
                if o not in(0,2,3):
                    s=w&0xffff; s-=(s>>15)<<16; lead.add(i+1+s)
        loads={}; conv=[]; lastld=[]
        seq=[]
        def flush():
            c=[k for k,_ in seq]
            # sequence of L (int load feeding conv) and C
            if c.count('C')>=2:
                s=''.join(c)
                key=inter if 'LCLC' in s else grp if 'LLC' in s else None
                if key is not None: key[st].append((n,f.addr,nm,s,seq[0][1]))
            seq.clear()
        for i,w in enumerate(W):
            if i in lead: loads.clear(); flush()
            o=w>>26; rs=(w>>21)&31; rt=(w>>16)&31; rd=(w>>11)&31; fd=(w>>6)&31
            cv=(o==17 and rs==20 and (w&63)==32)
            if cv and i>=2:
                j=i-1
                while j>=0 and W[j]==0: j-=1
                p=W[j]
                if p>>26==17 and (p>>21)&31==4 and ((p>>11)&31)==rd:
                    tot[st]+=1; fn[st].add((n,f.addr))
                    g=(p>>16)&31
                    # source load?
                    for k in range(j-1,max(-1,j-14),-1):
                        q=W[k]
                        if q>>26 in(32,33,35,36,37) and (q>>16)&31==g:
                            seq.append(('L',f.addr+4*k)); break
                    seq.append(('C',f.addr+4*i)); seq.sort(key=lambda x:x[1])
                    for kk in loads: loads[kk][1]+=1
            if o in image.STORES or o==18 and rs>=16 or o in(54,62): 
                if o in image.STORES: loads.clear()
            elif o in(32,33,35,36,37,55,49):
                k=(o,rs,w&0xffff)
                if k in loads: rel.append((loads[k][1],st,n,f.addr,nm,f.addr+4*loads[k][0],f.addr+4*i,w))
                loads[k]=[i,0]
            d=image.dest(w)
            ds=d if isinstance(d,(set,list,tuple)) else [d]
            for kk in list(loads):
                if kk[1] in ds and not(o in(32,33,35,36,37,55) and kk==(o,rs,w&0xffff) and rs!=rt): del loads[kk]
            if isbr(w): 
                loads.clear()
        flush()
print('conversions',tot,{k:len(v) for k,v in fn.items()})
print('interleaved',{k:len(v) for k,v in inter.items()},'grouped',{k:len(v) for k,v in grp.items()})
print('reload, conversion between:'); 
for r in rel:
    if r[0]: print(r[1],r[2],r[4],hex(r[5]),hex(r[6]),'%08x'%r[7])
print('reload, none between', sum(1 for r in rel if not r[0]), {s:sum(1 for r in rel if not r[0] and r[1]==s) for s in('open','done')})
for r in [r for r in rel if not r[0]][:int(sys.argv[1])]: print('   ',r[1],r[2],r[4],hex(r[5]),hex(r[6]),'%08x'%r[7])
print('interleaved open'); 
for r in inter['open']: print('  ',r[0],r[2],r[3])
print('interleaved done'); 
for r in inter['done'][:60]: print('  ',r[0],r[2],r[3])
