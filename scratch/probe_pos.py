import struct, os
FORCE={0x0004,0x000C,0x0014,0x0015,0x0016,0x0033,0x003C}
def stock_len(data,p,limit):
    """Walk a stock terrain stream from p. Return end offset, or None."""
    end=min(p+limit,len(data))
    while p+2<=end:
        t=struct.unpack_from('>H',data,p)[0]; p+=2
        if t==0x40:
            if p+2>end: return None
            n=struct.unpack_from('>H',data,p)[0]; p+=2+6*n
        elif t==0x44:
            if p+2>end: return None
            n=struct.unpack_from('>H',data,p)[0]
            if n>20: return None
            p+=2+12*n
        elif t==0x41: continue
        elif t==0x42: return p
        elif t==0x43: return None
        elif t<0x40 or t>=0x65:
            if p+2>end: return None
            n=struct.unpack_from('>H',data,p)[0]
            p+=2+(6+(2 if t in FORCE else 0))*n
        else: return None
    return None
V=r'D:\1\SM64 decomp\sm64-vanilla-clean\baserom.us.z64'
v=open(V,'rb').read()
b=open(r'D:\b3313_102_decomp\b3313v1.0.2 6150ce351a4b5263dfebff62.z64','rb').read()
def census(data,name):
    hits=0; best=0
    for p in range(0,len(data)-4,2):
        if data[p]==0 and data[p+1]==0: continue
        e=stock_len(data,p,0x40000)
        if e is not None and e-p>=12:
            hits+=1
            if e-p>best: best=e-p
    print(name,'positive stock streams:',hits,'best len',best)
census(v,'vanilla')
