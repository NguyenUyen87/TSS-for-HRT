import sys; sys.path.insert(0,'../../code/tss')
from fs import *
SC={'S1':100,'S2':400,'S3':1600,'S4':6400}; NS={'S1':30,'S2':30,'S3':20,'S4':30}
def d(sc,seed):
    I=gen_admission(SC[sc],seed); f=open(f'inst/{sc}_{seed}.txt','w')
    print(I['n'],I['m'],file=f); print(*I['q'],file=f); print(*I['cost'],file=f)
    for L in I['rlist']: print(len(L),*L,file=f)
    for T in I['ties']:
        print(len(T),file=f)
        for B in T: print(len(B),*B,file=f)
import os; os.makedirs('inst',exist_ok=True)
for sc in SC:
    for s in range(7000,7000+NS[sc]): d(sc,s)
for sc in('S2','S3'):
    for s in range(1000,1010): d(sc,s)
