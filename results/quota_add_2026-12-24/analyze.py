import pandas as pd,glob,numpy as np
from scipy.stats import wilcoxon,binomtest,PermutationMethod
R='../'
Q=pd.concat(pd.read_csv(f) for f in glob.glob(R+'rerun_2026-11-04/tabu_fix/E1E3_quality_S*.csv')+glob.glob(R+'ext_2026-11-09/E1E3_quality_S4_s*.csv'))
cut=pd.concat(pd.read_csv(f) for f in glob.glob(R+'cutoff_2026-11-14/cutq_S4*.csv'))
lb=Q.groupby(['scenario','seed','objective']).lb.first().astype(float).reset_index()
c=cut[cut.objective=='cost'][['scenario','seed','objective','bound','value','status']].rename(columns={'value':'ilpc'})
c['b2']=[v if s=='Optimal' else np.ceil(b-1e-6) for v,s,b in zip(c.ilpc,c.status,c.bound)]
lb=lb.merge(c[['scenario','seed','objective','b2']],how='left');lb['lb']=lb[['lb','b2']].max(axis=1)
A=pd.read_csv('qadd.csv').merge(lb,on=['scenario','seed','objective'])
O=pd.concat(pd.read_csv(f) for f in glob.glob(R+'ext_2026-11-09/e10_S*.csv')).merge(lb,on=['scenario','seed','objective'])
g=lambda on,v,l:(v-l) if on=='minmax' else 100*(v-l)/l
N={'ls':('TLS','Q-LS (10x evals)'),'tabu':('Tabu (10x evals)','Q-tabu (10x evals)'),'sa':('SA tuned (10x evals)','Q-SA (10x evals)')}
rows=[]
for on in('minmax','cost'):
    for sc in sorted(A.scenario.unique()):
        for me,(t,o) in N.items():
            a=A[(A.objective==on)&(A.scenario==sc)&(A.method==me)].set_index('seed')
            if a.empty: continue
            th=Q[(Q.objective==on)&(Q.scenario==sc)&(Q.method==t)].set_index('seed').value.astype(float).reindex(a.index)
            q=O[(O.objective==on)&(O.scenario==sc)&(O.method==o)].set_index('seed').value_lowered.reindex(a.index)
            print(f'{on:6} {sc} {me:4} n={len(a)} thr {g(on,th,a.lb).mean():.2f} quota {g(on,q,a.lb).mean():.2f} quota+add {g(on,a.value_lowered,a.lb).mean():.2f} feas%={100*a.feasible_frac.mean():.2f} addfeas%={100*a.add_feasible.sum()/max(1,a.add_tried.sum()):.2f} uses>kappa {(a.extra>a.kappa).sum()}')
    ps=[]
    for me,(t,o) in N.items():
        a=A[(A.objective==on)&(A.method==me)].set_index(['scenario','seed'])
        th=Q[(Q.objective==on)&(Q.method==t)].set_index(['scenario','seed']).value.astype(float).reindex(a.index)
        d=(th-a.value_lowered).values;nz=d[d!=0];p=wilcoxon(nz,method=PermutationMethod(n_resamples=20000,rng=0)).pvalue
        ps.append(p);print('  ',on,me,'n',len(d),'thr better',(d<0).sum(),'tie',(d==0).sum(),'quota+ better',(d>0).sum(),'p',p,'psign',binomtest(int((nz<0).sum()),len(nz)).pvalue)
    a=sorted(ps);print('   holm',[min(1,max((3-i)*a[i] for i in range(k+1))) for k in range(3)])
