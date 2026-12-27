# four-point checker + own extension test; graph/BFS based
import sys,re
from itertools import combinations
from collections import deque
import os
D=os.path.dirname(os.path.abspath(__file__))+'/'
def parse(s):
    # returns adjacency; root of string is suppressed if degree 2
    pos=0;adj={};cnt=[0];seen=[]
    def new():
        cnt[0]+=1;k=('i',cnt[0]);adj[k]=set();return k
    def node():
        nonlocal pos
        if s[pos]=='(':
            pos+=1;me=new()
            while True:
                c=node();adj[me].add(c);adj[c].add(me)
                if s[pos]==',':pos+=1;continue
                assert s[pos]==')';pos+=1;return me
        m=re.match(r'\d+',s[pos:]);pos+=m.end();k=int(m.group());assert k not in adj;adj[k]=set();return k
    r=node();assert pos==len(s)
    if len(adj[r])==2:
        a,b=adj.pop(r);adj[a].remove(r);adj[b].remove(r);adj[a].add(b);adj[b].add(a)
    return adj
def valid(adj,n):
    lv=[v for v in adj if isinstance(v,int)]
    assert sorted(lv)==list(range(1,n+1))
    assert all(len(adj[v])==(1 if isinstance(v,int) else 3) for v in adj)
    assert len(adj)==2*n-2 and sum(map(len,adj.values()))==2*(2*n-3)
    assert len(bfs(adj,lv[0]))==len(adj)
def bfs(adj,s):
    d={s:0};q=deque([s])
    while q:
        u=q.popleft()
        for w in adj[u]:
            if w not in d:d[w]=d[u]+1;q.append(w)
    return d
def topo(adj,n):
    d={i:bfs(adj,i) for i in range(1,n+1)};r=[]
    for a,b,c,e in combinations(range(1,n+1),4):
        t=(d[a][b]+d[c][e],d[a][c]+d[b][e],d[a][e]+d[b][c]);m=min(t);assert t.count(m)==1 and sorted(t)[1]==sorted(t)[2]
        r.append(t.index(m))
    return r
def ext(adj,n):
    out=[];es={frozenset((u,v)) for u in adj for v in adj[u]};assert len(es)==2*n-3
    for e in es:
        u,v=e;A={k:set(x) for k,x in adj.items()};A[u].remove(v);A[v].remove(u);A['m']={u,v,n+1};A[u].add('m');A[v].add('m');A[n+1]={'m'}
        d={i:bfs(A,i) for i in range(1,n+2)};z=n+1;b=[0,0,0]
        for q,(a,c,f) in enumerate(combinations(range(1,n+1),3)):
            t=(d[z][a]+d[c][f],d[z][c]+d[a][f],d[z][f]+d[a][c]);b[t.index(min(t))]|=1<<q
        out.append(b)
    return out
inv=set();ntot=0;extc=0;mincommon=99
for f in('example13.txt','triples13.txt'):
    for line in open(D+f):
        if not line.strip():continue
        T=[parse(x.strip().replace(' ','')) for x in line.strip().rstrip(';').split(';')]
        assert len(T)==3
        for t in T:valid(t,13)
        q=[topo(t,13) for t in T]
        com=sum(a==b==c for a,b,c in zip(*q));assert com==0,(f,line)
        ntot+=1
        E=[ext(t,13) for t in T]
        for x in E[0]:
            for y in E[1]:
                g=[x[i]&y[i] for i in range(3)]
                for z in E[2]:
                    k=sum(bin(g[i]&z[i]).count('1') for i in range(3));mincommon=min(mincommon,k);extc+=k==0
print('lines ok',ntot,'extensions',extc,'min common quartets among extensions',mincommon)
