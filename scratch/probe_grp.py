import os, sys, struct, collections
sys.path.insert(0, r'D:\b3313_102_decomp')
from tools.rom import Rom
r = Rom()
def recs(p, end):
    out=[]
    while p+16<=end:
        f=struct.unpack_from('>6h3bB', r.data[p:p+16])
        if f[9]!=0xFF: break
        out.append(f); p+=16
    return out
for name,p,end in [('C1a2',0x151E0D0,0x1535280),('C1a1',0x14E2F30,0x14E2FF0),('C2a0',0x18E2CD0,0x18E2CD0+1712*16)]:
    R=recs(p,end); n=len(R)
    print('===',name,n,'recs  n%3=',n%3)
    g=collections.Counter(); i=0; sizes=[]
    while i<n:
        j=i+1
        while j<n and R[j][5:8]==R[i][5:8] and R[j][4]==R[i][4] and R[j][3]==R[i][3]: j+=1
        sizes.append(j-i); g[j-i]+=1; i=j
    print(' group sizes (same f3,f4,f5,nx,ny,nz):', dict(sorted(g.items())[:12]))
    # check f4/f5 constant within same-normal groups
    same=collections.Counter()
    i=0
    while i<n:
        j=i+1
        while j<n and R[j][5:8]==R[i][5:8]: j+=1
        same[(j-i, len({x[4:6] for x in R[i:j]}))]+=1; i=j
    print(' (normal-runlen, distinct f4f5):', dict(list(same.most_common())[:10]))
    for x in R[:9]: print('  ',x)
