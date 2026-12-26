#!/usr/bin/env python3
"""A draft of em_post.py in a third of the length.

    tools/dk.sh python3 process/tools/em_view.py scratch/f/211C08.cpp [FROM TO]

K 02 03: = case OBJ_ID_EM02: case OBJ_ID_EM03:   M38 = motion and seq from m_pData[38] and [39]   P = the same in a call   BR = break
aRN = addNullSpeed_Rotation(1.0f); addNullSpeed(1.0f)
"""
import re,sys
s=open(sys.argv[1]).read()
s=re.sub(r'(?:^ *case OBJ_ID_EM\w\w:\n)+',lambda m:re.match(' *',m.group(0)).group(0)+'K '+' '.join(re.findall(r'EM(\w\w)',m.group(0)))+':\n',s,flags=re.M)
s=re.sub(r'\n *motion = m_pData\[(\d+)\] \+ \(u32\)m_pData;\n *seq = m_pData\[(\d+)\] \+ \(u32\)m_pData;',lambda m:' M%s'%m.group(1)+('' if int(m.group(2))==int(m.group(1))+1 else ',%s'%m.group(2)),s)
s=re.sub(r'\n *break;',' BR',s)
s=re.sub(r'm_pData\[(\d+)\] \+ \(u32\)m_pData, m_pData\[(\d+)\] \+ \(u32\)m_pData',r'P\1,P\2',s)
s=s.replace('addNullSpeed_Rotation(1.0f);','aR;').replace('addNullSpeed(1.0f);','aN;')
s=re.sub(r'aR;\s*aN;','aRN;',s)
s=re.sub(r'^( +)',lambda m:' '*(len(m.group(1))//4),s,flags=re.M)
s=re.sub(r'\n *}\n( *)} else {',r' }\n\1} else {',s)
L=s.split('\n'); a,b=(int(x) for x in sys.argv[2:4]) if len(sys.argv)>3 else (1,len(L))
print('\n'.join(L[a-1:b])); print(len(L),'lines')
