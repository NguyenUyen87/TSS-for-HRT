import sys,subprocess as sp,json,csv,glob,os,itertools
from concurrent.futures import ThreadPoolExecutor as P
sys.path.insert(0,'../../code/tss')
import pandas as pd
def call(a):
    o=sp.run(['./qf']+[str(x) for x in a],capture_output=True,text=True).stdout.strip()
    assert o and 'ERR' not in o and 'UNST' not in o,(a,o); return [float(x) for x in o.split(',')]
if sys.argv[1]=='tune':
    from fs import *; from meta import scal
    SC={'S2':400,'S3':1600}; jobs=[]
    grid=[('sa',a,b) for a in(.2,.5,.8) for b in(.95,.99,.995)]+[('tabu',t,s) for t in(5,10,20,-1) for s in(.25,.5,1.0)]
    for sc in SC:
        for sd in range(1000,1010):
            I=gen_admission(SC[sc],sd)
            for on,phi in(('minmax',phi_max),('cost',phi_cost)):
                r=tls(I,phi)
                for g in grid: jobs.append((sc,sd,on,g,r['obj'][0],[f'inst/{sc}_{sd}.txt',on,g[0],1,10*r['evals'],g[1],g[2],sd]))
    with P(2) as ex: res=list(ex.map(lambda j:call(j[5]),jobs))
    d=pd.DataFrame([dict(on=j[2],me=j[3][0],a=j[3][1],b=j[3][2],rel=r[0]/j[4]) for j,r in zip(jobs,res)])
    g=d.groupby(['on','me','a','b']).rel.mean().reset_index().sort_values('rel'); g.to_csv('tune.csv',index=False)
    b=g.groupby(['on','me']).first().reset_index(); print(b); b.to_csv('best.csv',index=False)
else:
    b=pd.read_csv('best.csv').set_index(['on','me'])
    d=pd.concat(pd.read_csv(f) for f in glob.glob('../ext_2026-11-09/e10_S*.csv'))
    d=d[d.method=='Q-LS (10x evals)'].sort_values(['scenario','seed','objective']); jobs=[]
    for r in d.itertuples():
        for me in('ls','sa','tabu'):
            p=(0,0) if me=='ls' else tuple(b.loc[(r.objective,me),['a','b']])
            jobs.append((r.scenario,r.seed,r.objective,me,r.tls_value,[f'inst/{r.scenario}_{r.seed}.txt',r.objective,me,1,10*r.tls_evals,*p,r.seed]))
    f=open('qadd.csv','w'); w=csv.writer(f); w.writerow('scenario,seed,objective,method,value,value_lowered,evals,feasible_frac,add_tried,add_feasible,kappa,extra,tls_value'.split(','))
    with P(2) as ex:
        for j,r in zip(jobs,ex.map(lambda j:call(j[5]),jobs)): w.writerow(list(j[:4])+r+[j[4]]); f.flush()
    print('ALLDONE',flush=True)
