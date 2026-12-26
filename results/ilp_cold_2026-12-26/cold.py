import sys,csv,os; sys.path.insert(0,os.path.join(os.path.dirname(os.path.abspath(__file__)),'..','..','code','tss'))
from fs import *; from ext2 import Model
on,seed=sys.argv[1],int(sys.argv[2]); I=gen_admission(6400,seed); phi=phi_cost if on=='cost' else phi_max
rt=tls(I,phi); md=Model(I,on,'cutoff'); hs=md.highs(time_limit=900)
try:
    hs.setOptionValue('output_flag',True); hs.setOptionValue('log_to_console',False); hs.setOptionValue('log_file',f'log_{on}_{seed}.txt')
except Exception as e: print(e)
r=md.solve(hs); ok=''
if r['M'] is not None:
    ld=[0]*I['m']
    for h in r['M']:
        if h>=0: ld[h]+=1
    ok=strongly_stable(I,r['M'],[max(a,b) for a,b in zip(I['q'],ld)])
csv.writer(open('cold_rerun.csv','a')).writerow([on,seed,rt['obj'][0],r['status'],r['obj'],r['bound'],round(r['time'],1),ok])
