# decode level_13.bin into Newick and check each triple independently (split-based)
import struct,sys
from itertools import combinations
n=int(sys.argv[1]);d=open(f'level_{n}.bin','rb').read()
P=1
for k in range(2,n):P*=2*k-3
def dec(c):
    s={}
    for k in range(n-1,1,-1): s[k]=c%(2*k-3);c//=2*k-3
    t=1                       # nested tuples below leaf 0
    for k in range(2,n):
        i=s[k];tgt=i+1 if i<k-1 else None
        node=None if tgt else 2+(i-(k-1))
        def mn(u): return u if isinstance(u,int) else min(mn(u[0]),mn(u[1]))
        def go(u):
            if isinstance(u,int): return (u,k) if u==tgt else u
            if node is not None and max(mn(u[0]),mn(u[1]))==node: return (u,k)
            return (go(u[0]),go(u[1]))
        t=go(t)
    return t
def nw(u): return str(u+1) if isinstance(u,int) else '('+nw(u[0])+','+nw(u[1])+')'
for i in range(0,len(d),16):
    c=int.from_bytes(d[i:i+16],'little');T=[]
    for _ in range(3): T.append(dec(c%P));c//=P
    print(' '.join('(1,'+nw(t)+');' for t in T))
