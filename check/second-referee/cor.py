# exact rational checks of the printed algebra
from fractions import Fraction as F
for j in range(60): assert 4*(j+1)**2*(3*j+1)-(2*j+1)**2*(3*j+4)==j and (2*j+1)**2>=4*j*(j+1)
for k in range(60):
  for s in range(3):
    h=3*k+s; assert 9*(h-k)**2*(3*k+1)-4*h**3==36*k*k+9*s*(4-s)*k+s*s*(9-4*s)>=0
assert F(9,2)<F(413,250)**3 and F(15,2)**2>F(19,5)**3 and 5*F(413,250)-F(3,5)*F(19,5)<6
for l in open('d.txt'):
  M,N,T=map(int,l.split())
  assert M*M<=2*N**3 and 2*N**3<=9*M*M and 64*T**3<=27*M**5
  if M**5>512*T**3: print("T lower bound fails at M =",M)
  if M:  # (5) cubed exactly: A>=3/5 X^(2/3)
    assert (F(6*T,M)+F(4,3))**3>=F(27,125)*(3*M)**2
    assert (5*N-F(13,6)-F(8*T,M))**3>=F(27,125)*F(15*M,2)**2
# recurrence vs bounds (3), row shape, exact Q_k/P_k, exact scheme on Z incl. negatives
from math import comb
for M in range(2,200):
  m=M//2;u={0:m};r=0;cs=[]
  while any(u.values()):
    for d in range(-r,r+1,2):
      p=F(m*comb(r,(r+d)//2),2**r); assert p-F(r,2)<=u[d]<=p
      if d>=0 and u[d]: assert u[d]>u.get(d+2,0)
    r+=1;u={d:(u.get(d-1,0)+u.get(d+1,0))//2 for d in range(-r,r+1,2)}
print("ok")
