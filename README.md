# TSS-for-HRT: Threshold Space Search for strongly stable matchings with ties

Code, instances and raw results for

> U. T. Nguyen and S. X. Tran, *Fair seats at minimum cost: Equal treatment of tied applicants by threshold search*. Manuscript submitted for publication, 2026.

The setting is the Hospitals/Residents problem with ties on the hospital side (HR-HT). When no strongly stable matching exists, quotas must be raised; we minimise the maximum increase (MinMax) or a weighted increase (MinSum-Cost), and we study capacity transfer under a fixed total capacity and the fewest unfair rejections for a budget of extra seats.

Threshold search keeps a vector of proposal thresholds instead of a quota vector and evaluates it by the threshold algorithm TA. Every threshold vector yields a strongly stable augmentation, so no stability check is needed, and raising a threshold can be evaluated incrementally. Threshold local search (TLS), threshold greedy, tabu search, simulated annealing and iterated local search are threshold searches.

Names: the code and result files use short forms that the article spells out: TSS = threshold search, SA = simulated annealing, ILS = iterated local search, STB = lottery (single tie-breaking), Transfer = capacity transfer.

All instances are **synthetic**. They are generated from the seeds given below and calibrated only to aggregate public statistics (the 2026 national percentile tables in `data/moet2026/`) and to Circular 06/2026/TT-BGDĐT (`data/regulations/`). The repository contains no personal or institutional data.

Numbers of sections, algorithms, results, equations, tables and figures refer to the article. The repository also contains experiments that the article does not report; they are marked as such below. Labels printed by the analysis scripts inside `results/` (e.g. "Table 8") are those of earlier drafts and are kept unchanged so that the stored outputs match the scripts.

## Algorithms of the article

| Article | Code |
|---|---|
| Algorithm 1, threshold algorithm TA (Sect. 4.1) | `code/tss/fs.py`: `TA.solve`, `TA.run` |
| Incremental evaluation of a raised threshold (Sect. 4.3, Proposition 4) | `code/tss/fs.py`: `eval_raise` |
| Algorithm 2, threshold local search TLS (Sect. 4.3) | `code/tss/fs.py`: `tls` |
| Baselines over thresholds: greedy, simulated annealing, tabu search, iterated local search (Sect. 5.1, "Methods and budgets") | `code/tss/meta.py`: `greedy`, `sa`, `tabu`, `ils` (common scheme `Searcher`) |
| Integer program (1)–(3) (Sect. 4.4, Proposition 8) | `code/tss/ext2.py`: `Model(form='cutoff')` |
| Equivalent model with one constraint (3) for each acceptable pair (Sect. 5.1, lower bounds) | `code/tss/fs.py`: `ilp`; `code/tss/ext2.py`: `Model(form='compact')` |
| Capacity transfer (Sect. 4.4, Definition 2) | `code/tss/fs.py`: `transfer_ilp` |
| Fewest unfair rejections with a seat budget (Sect. 4.4, Definition 3, Table 5) | `code/tss/ext.py`: `min_unfair_ilp` |
| Hybrid rule (Sect. 5.5, Table 5) | `code/tss/ext.py`: `hybrid_rule` |
| Lottery and Vietnamese rule with fixed quotas (Sect. 5.5, Table 5) | `code/tss/e6e8.py` |
| Quota-space searches, basic moves (Sect. 5.2) | `code/tss/ext.py`: `qsearch` |
| Quota-space searches, extended moves (Sect. 5.2, "quota+") | `code/tss/qsearch_add.cpp` |
| Instance generator (Sect. 5.1) | `code/tss/fs.py`: `gen_admission` |
| Instances calibrated to the 2026 rules (Sect. 5.4, Table 5) | `code/tss/nat26.py` |
| Independent strong-stability checker (Definition 1, Sect. 5.1) | `code/tss/fs.py`: `strongly_stable` |
| Boundary-tie model, eq. (4) and Fig. 3 (Sect. 5.4) | `code/tss/e13_model.py`; exact form: `results/e13_exact_2026-12-29/e13_exact.py` |
| Not reported in the article: TLS-T, LNS-ILP, the Hungarian rule, other ILP forms (`chain`, `bigM`) | `code/tss/meta.py`: `tls_t`; `code/tss/ext2.py`: `lns_ilp`, `Model`; `code/tss/e6e8.py` |

## Contents

| Folder | Content |
|---|---|
| `code/tss/` | Python code of all methods and the experiment drivers (`run_*.py`). Tests: `test_algorithms.py` (Algorithms 1–2 and the incremental evaluation as stated, reproduction of the stored S1–S2 results), `test_basic.py`, `verify.py` (results of Sects. 4.1–4.2). |
| `code/tools/` | Theory checks, statistical tests, plotting. |
| `results/` | Raw per-instance CSV files of every experiment, one folder per run, with the commands or scripts of the run where they were kept (see below). |
| `data/` | Public calibration data (2026 percentile tables, regulation). |

## Where each result comes from

Folders below `results/`.

| Article | Results folder(s) |
|---|---|
| Checks of Lemma 1, Theorems 3 and 5 and Proposition 4 (Sect. 5.1, "Environment and statistics") | `rerun_2026-11-04/verify/`, `code/tools/ta_theory_check.py`, `code/tss/test_basic.py`, `code/tss/test_algorithms.py` |
| Tables 2 and 4 (scenarios, quality S1–S4), Sect. 5.3 "MinMax" and "MinSum-Cost" | `rerun_2026-11-04/ladder_*`, `quality_*`, `tabu_fix/`; S4: `ext_2026-11-09/E1E3_quality_S4_*`; ILP (1)–(3): `cutoff_2026-11-14/cutq_*`; statistics: `unify_2026-11-10/`, `unify_cutoff/` |
| Table 3 (thresholds versus quotas, Sect. 5.2) | `ext_2026-11-09/e10_*`, `E10_tests.csv`; extended moves ("quota+"): `quota_add_2026-12-24/` |
| ILP without a starting solution (Sect. 5.3) | `ilp_cold_2026-12-26/`; earlier runs with the per-pair model: `ext_2026-11-09/e11_*` (`e11cp_*`: CP-SAT, not reported in the article) |
| Scalability and incremental evaluation (Sect. 5.3, "Scalability") | `rerun_2026-11-04/scale_*`, `incr/`; `timing_idle_2026-11-13/` |
| Costs growing with prestige, costs 0 or 1 (Sects. 5.3 and 6) | `review_2026-11-13/costsens_*` |
| Share of first choices under the cheapest augmentation (Sect. 5.3) | `ext2_2026-11-09/e15_*` |
| Score rounding and sensitivity (Sect. 5.4, Fig. 3 points) | `rerun_2026-11-04/gran/`; `unify_2026-11-10/table2_and_sens.py` |
| Boundary-tie model (Sect. 5.4, eq. (4), Fig. 3 lines) | `ext_2026-11-09/e13/`; exact form of eq. (4): `e13_exact_2026-12-29/` |
| The Vietnamese rules of 2026 (Sect. 5.4) | `rerun_2026-11-04/nat26_*`, `review_2026-11-13/merged/` |
| Capacity transfer (Sect. 5.5) | `rerun_2026-11-04/transfer_*`; `review_2026-11-13/` (`E7_delta_*`, `transfer_S1_redo/`); `cutoff_2026-11-14/transfer_cut_*` |
| Manipulation test (Sect. 5.5) | `review_2026-11-13/manip_*` |
| Table 5 (unfair rejections and extra seats) | `rerun_2026-11-04/e8_*`; `ext_2026-11-09/E14_all.csv`, `e14_*`, `e11_*`; `ext2_2026-11-09/f3e6_*`; `review_2026-11-13/e14lite_*` |
| Not reported in the article: LNS-ILP, anytime trajectories, other ILP forms, multi-start TLS, fewer subject combinations | `lnscut_2026-11-14/`; `ext2_2026-11-09/anytime_*`, `e12_*`, `b8_*`, `b6_*`, `e16_*`; `chain_2026-11-11/` |

Seeds: S1–S4 7000+, S5 7100+, S6 7200+; granularity 40000+; sensitivity 50000+; structural checks 30000+; tuning 1000–1009; 2026-rule markets 8000+.

## Environment and usage

Python ≥ 3.11 (results produced with Python 3.13 and NumPy 2.5), packages in `code/tss/requirements.txt` (HiGHS via `highspy` 1.15.1). Exception: the runs of the integer program (1)–(3) without a starting solution in `results/ilp_cold_2026-12-26/` used HiGHS 1.16.1 on a two-core Linux server (Sect. 5.3 of the article).

```
python3 -m venv .venv && .venv/bin/pip install -r code/tss/requirements.txt
cd code/tss
../../.venv/bin/python test_algorithms.py ../../results   # Algorithms 1-2, incremental evaluation; reproduces the stored S1-S2 results
../../.venv/bin/python test_basic.py                      # running example, brute force, incremental = scratch
../../.venv/bin/python nat26.py rule2026 5 300            # 2026-rule instances, 5 seeds, ILP limit 300 s
```

The folders `ext_2026-11-09`, `ext2_2026-11-09`, `lnscut_2026-11-14`, `cutoff_2026-11-14` and `review_2026-11-13` contain the exact commands of their runs (`run_one.sh`, `jobs.txt`); `chain_2026-11-11`, `timing_idle_2026-11-13`, `unify_2026-11-10`, `quota_add_2026-12-24` and `ilp_cold_2026-12-26` contain the scripts that produced them; `rerun_2026-11-04` was produced by the drivers in `code/tss/`. Running times depend on the machine and on parallel load (see the paragraph "Environment and statistics", Sect. 5.1 of the article).

## Quota-space search with seat-adding moves

`code/tss/qsearch_add.cpp` and `results/quota_add_2026-12-24/` contain the experiment of Sect. 5.2 ("Extended moves", Table 3, column "quota+"). See `results/quota_add_2026-12-24/README.md` for build and run instructions.

## Citation

If you use this code, please cite the article above.

## Licence

Code: MIT licence (see `LICENSE`). Data and results: CC BY 4.0. The regulation in `data/regulations/` is a public document of the Ministry of Education and Training of Vietnam.
