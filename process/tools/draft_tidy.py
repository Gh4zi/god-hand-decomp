#!/usr/bin/env python3
"""Shortens a draft of draft.py for reading: about half the size.

    python process/tools/draft_tidy.py scratch/draft/r601.cpp

The loops that turn a name into a number become the string itself (SearchOM("door00")), declarations of temp_ and var_ are dropped, calls
through the virtual table become methods, RFLAG stands for g_RoomSave.m_pSave->m_Flag. Only for reading: the output does not compile."""
import re,sys
t=open(sys.argv[1]).read().split('\n')
out=[];i=0;names={}
while i<len(t):
    l=t[i]
    if l.startswith('}'):names={}
    m=re.match(r'(\s*)if \(\*(.+?) != 0\) \{$',l)
    if m:
        d=0;j=i
        while j<len(t):
            d+=t[j].count('{')-t[j].count('}')
            if d==0:break
            j+=1
        b=t[i:j+1]
        a=re.search(r'(\w+) \|= \(s64\)','\n'.join(b))
        if a and len(b)<20:
            s=m.group(2)
            for k in range(6):
                if '"' in s:break
                r=None
                for x in reversed(out):
                    q=re.match(r'\s*'+re.escape(s)+r' = (.*);$',x)
                    if q:r=q.group(1);break
                if r is None:break
                s=r
            q=re.search(r'"[^"]*"',s)
            names[a.group(1)]=q.group(0) if q else s
            i=j+1;continue
    if names:
        l=re.sub(r'\b(var_\w+)\b',lambda q:names.get(q.group(1),q.group(1)),l)
    if re.match(r'\s*(var_\w+|"[^"]*") = (0|"[^"]*"|\(const s8 \*\) .*);$',l) and re.match(r'\s*(var_a[123]|")',l): i+=1;continue
    if re.match(r'\s+[\w ]+ \**(temp|var)_\w+;$',l): i+=1;continue
    out.append(l);i+=1
txt='\n'.join(out)
txt=re.sub(r'([\w.>()-]+?)->vtbl->v\d+_(\w+)\(\1 \+ \1->vtbl->d\d+(?:, )?(.*?)(?:, )?\1->vtbl->v\d+_\2\)',r'\1->\2(\3)',txt)
txt=txt.replace('Sce()->m_Task.m_pTask->','Sce()->').replace('g_RoomSave.m_pSave->m_Flag','RFLAG')
txt=re.sub(r'\(+(\w+ \*)\) (\w+)\)+->',r'((\1)\2)->',txt)
txt=re.sub(r'(\w+) = Getplayer\(\);((?:\n.*?){1,6}?)\1->',r'\2Getplayer()->',txt)
txt=re.sub(r'Snd.SeCall\((.*), -1, -1, 0, 0\)',r'Snd.SeCall(\1, -1, -1, 0, 0)',txt)
k=txt.find('extern "C"')
print(re.sub(r'\n\s*\n+','\n',re.sub(r'\n(#if 0|#endif|INCLUDE_ASM).*','',txt[k:])))
