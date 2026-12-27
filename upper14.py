from itertools import product
def rows(s):return [(a,b,s-a-b) for a in range(s+1) for b in range(s-a+1)]
n=14;bad=tot=0
for R in rows(n):
    if max(R)>7:continue
    for r in product(*map(rows,R)):
        C=[sum(x) for x in zip(*r)]
        if max(C)>7:continue
        tot+=1;ok=False
        for i,j in product(range(3),range(3)):
            cells=[0]*4
            for p,q in product(range(3),range(3)):cells[2*(p==i)+(q==j)]+=r[p][q]
            ok|=any(min(x,y)>=3 and x+y>=7 for x,y in((cells[3],cells[0]),(cells[2],cells[1])))
        bad+=not ok
print(tot,bad)
