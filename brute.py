# independent brute-force count of ordered labelled triples with no common quartet, n<=6
from itertools import combinations
def trees(n):
    # tree as set of nontrivial splits built by insertion on edge lists
    L=[[frozenset([0]),frozenset([1]),frozenset([2])]] # edges = side not containing... store as splits (one side)
    for k in range(3,n):
        M=[]
        for t in L:
            for i,e in enumerate(t):
                new=[]
                full=set(range(k))
                for j,f in enumerate(t):
                    if j==i: continue
                    # new leaf goes on the side of f where edge e lies: side containing e or its complement
                    g=full-f
                    # e lies within side f if one side of e is a strict subset of f
                    if e<f or (full-e)<f: new.append(frozenset(f|{k}))
                    else: new.append(frozenset(f))
                new+= [frozenset(e),frozenset(e|{k}),frozenset([k])]
                M.append(new)
        L=M
    return L
def code(t,n):
    r=0;q=0
    for a,b,c,d in combinations(range(n),4):
        s=None
        for f in t:
            x=[v in f for v in (a,b,c,d)]
            if sum(x)==2: s=[x[0]==x[1],x[0]==x[2],x[0]==x[3]].index(True)
        r|=1<<(3*q+s);q+=1
    return r
for n in (4,5,6):
    C=[code(t,n) for t in trees(n)]; assert len(set(C))==len(C)
    tot=0
    for x in C[:]:
        for y in C:
            z=x&y; tot+=sum(1 for w in C if not z&w)
    print(n,len(C),tot)
