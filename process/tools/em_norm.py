"""Short drafts (scratch/w/ADDR.c): brings the arms of each `switch (irand() ..)` into the order of the game, `case 0: default:` first, then 1, 2, 3: em_norm.py FILE .."""
import re,sys
for a in sys.argv[1:]:
    p=a; L=open(p).read().split('\n'); out=[]; i=0
    ind=lambda l:len(l)-len(l.lstrip())
    while i<len(L):
        if re.match(r' *switch \(irand\(\) [&%] \d\) \{$',L[i]):
            n=ind(L[i]); j=i+1
            while not (ind(L[j])==n and L[j].strip().startswith('}')): j+=1
            arms=[]; lab=[]; body=[]
            for l in L[i+1:j]:
                m=re.match(r' *(case \d|default):(.*)$',l) if ind(l)==n else None
                if m:
                    if body: arms.append((lab,body)); lab=[]; body=[]
                    lab.append(m.group(1))
                    if m.group(2).strip(): body.append(' '*(n+1)+m.group(2).strip())
                else: body.append(l)
            arms.append((lab,body))
            key=lambda x:min([0 if t in('default','case 0') else int(t[5:]) for t in x[0]])
            out.append(L[i])
            for lab,body in sorted(arms,key=key):
                if 'default' in lab: lab=['case 0','default']
                out+=[' '*n+t+':' for t in lab]+body
            i=j
        else: out.append(L[i]); i+=1
    open(p,'w').write('\n'.join(out))
