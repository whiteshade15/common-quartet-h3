# usage: verify.py FILE  : each line = three Newick trees; checks same leaf set, binary, no common quartet
import sys
from itertools import combinations
def parse(s):
    sp=[];p=0
    def go():
        nonlocal p
        if s[p]=='(':
            p+=1;L=[go()]
            while s[p]==',':p+=1;L.append(go())
            assert s[p]==')';p+=1;assert len(L)==2
            assert not L[0]&L[1];r=L[0]|L[1]
        else:
            q=p
            while s[p].isdigit():p+=1
            r=frozenset([int(s[q:p])])
        sp.append(r);return r
    X=go();assert s[p]==';' and p==len(s)-1
    return X,sp
def quartets(X,sp):
    Q=set()
    for A in sp:
        for a in combinations(sorted(A),2):
            for b in combinations(sorted(X-A),2): Q.add(frozenset([a,b]))
    n=len(X);assert len(Q)==n*(n-1)*(n-2)*(n-3)//24   # fully resolved
    return Q
N=0
for l in open(sys.argv[1]):
    t=[parse(x) for x in l.split()];assert len(t)==3 and t[0][0]==t[1][0]==t[2][0]
    q=[quartets(*x) for x in t];c=q[0]&q[1]&q[2]
    assert not c,(l,c);N+=1
print('OK',N,'triples, leaves',len(t[0][0]),'no common quartet')
