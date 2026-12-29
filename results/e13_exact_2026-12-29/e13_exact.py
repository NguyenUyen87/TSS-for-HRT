"""Adds pred_no_ssm_exact to e13_model.csv: P(extra seats needed) = 1 - prod_h (1 - exp(-lambda_h g)) / (lambda_h g)
(eq. (7) of the article). Densities are recomputed at g = 1; the old column pred_no_ssm is reproduced as a check."""
import sys, os, math
import pandas as pd
here = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.environ.get('TSS', os.path.join(here, '..', '..', 'code', 'tss')))
from fs import gen_admission, TA
from e13_model import densities
d = pd.read_csv(sys.argv[1]); L = {}
for n, s in sorted(set(zip(d.n, d.seed))):
    I = gen_admission(int(n), 40000 + int(s), g=1.0); L[n, s] = densities(I, TA(I).solve(I['q']))
f = lambda x: 1.0 if x == 0 else -math.expm1(-x) / x
old = [1 - math.prod(max(0.0, 1 - l * g / 2) for l in L[n, s]) for n, s, g in zip(d.n, d.seed, d.g)]
assert max(abs(a - b) for a, b in zip(old, d.pred_no_ssm)) < 1e-9
d['pred_no_ssm_exact'] = [1 - math.prod(f(l * g) for l in L[n, s]) for n, s, g in zip(d.n, d.seed, d.g)]
d.to_csv('e13_model_exact.csv', index=False)
print(d.groupby(['n', 'g'])[['observed_no_ssm', 'pred_no_ssm', 'pred_no_ssm_exact','observed_extra_pct','pred_boundary_tie_pct']].mean().round(3))
