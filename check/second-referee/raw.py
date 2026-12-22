# literal game on (x,y), random legal order, from the paper's definition; no recurrences
import random, sys
from collections import defaultdict
def game(M,rng):
    c=defaultdict(int); f=0; reached=set()
    if M: c[0,0]=M; reached.add(0)
    act=[(0,0)] if M>=2 else []
    while act:
        i=rng.randrange(len(act)); x,y=act[i]
        c[x,y]-=2; f+=1
        if c[x,y]<2: act[i]=act[-1]; act.pop()
        for w in((x+1,y),(x,y+1)):
            c[w]+=1; reached.add(w[0]+w[1])
            if c[w]==2: act.append(w)
    return len(reached),f,max(reached,default=-1)+1
rng=random.Random(5)
for M in range(0,601):
    a={game(M,rng) for _ in range(3)}
    assert len(a)==1; N,T,h=a.pop(); assert N==h
    print(M,N,T)
