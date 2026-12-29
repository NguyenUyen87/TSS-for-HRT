# TSS-for-HRT: Threshold Space Search for strongly stable matchings with ties

Code, instances and raw results for

> U. T. Nguyen and S. X. Tran, *Fair seats at minimum cost: Equal treatment of tied applicants in centralised admissions*. Manuscript submitted for publication, 2026.

The setting is the Hospitals/Residents problem with ties on the hospital side (HR-HT). When no strongly stable matching exists, quotas must be raised; we minimise the maximum increase (MinMax) or a weighted increase (MinSum-Cost), and we study capacity transfer under a fixed total capacity.

Threshold Space Search (TSS) keeps a vector of proposal thresholds instead of a quota vector and evaluates it by the threshold algorithm TA. Every threshold vector yields a strongly stable augmentation, so no stability check is needed, and raising a threshold can be evaluated incrementally. Threshold local search (TLS), tabu search, simulated annealing, ILS and the matheuristic LNS-ILP are TSS methods.

Names: the code and result files use short forms that the article spells out: TSS = threshold search, SA = simulated annealing, ILS = iterated local search, LNS-ILP = cluster re-optimisation, STB = lottery, Transfer = capacity transfer.

All instances are **synthetic**. They are generated from the seeds given below and calibrated only to aggregate public statistics (the 2026 national percentile tables in `data/moet2026/`) and to Circular 06/2026/TT-BGDĐT (`data/regulations/`). The repository contains no personal or institutional data.

## Algorithms of the article

Numbers refer to the article; "S" numbers refer to its Supplementary Material.

| Article | Code |
|---|---|
| Algorithm 1, threshold algorithm TA | `code/tss/fs.py`: `TA.solve`, `TA.run` |
| Algorithm 2, threshold local search TLS; TLS-T (Sect. S13) | `code/tss/fs.py`: `tls`; `code/tss/meta.py`: `tls_t` |
| Algorithm S1, LNS-ILP | `code/tss/ext2.py`: `lns_ilp` |
| Algorithm S2, Threshold Space Search (generic scheme) | `code/tss/meta.py`: `Searcher` |
| Algorithm S3, EvalRaise (incremental evaluation, Proposition 4) | `code/tss/fs.py`: `eval_raise` |
| Table S13, TSS methods | `code/tss/meta.py`: `greedy`, `tls_t`, `tabu`, `sa`, `ils` |
| Integer program (1)–(3), cut-off form (4) | `code/tss/fs.py`: `ilp`; `code/tss/ext2.py`: `Model` |
| Transfer (5)–(6) | `code/tss/fs.py`: `transfer_ilp` |
| Fewest unfair rejections with a seat budget (Table 6) | `code/tss/ext.py`: `min_unfair_ilp` |
| Quota-space searches, basic moves (Sect. 5.2) | `code/tss/ext.py`: `qsearch` |
| Quota-space searches, extended moves (Sect. 5.2, "quota+") | `code/tss/qsearch_add.cpp` |
| Admission rules with fixed quotas: STB, Vietnamese rule, Hungarian rule (Sect. 5.6) | `code/tss/e6e8.py` |
| Instance generator (Sect. 5.1) | `code/tss/fs.py`: `gen_admission` |
| Instances calibrated to the 2026 rules (Table 5, Sect. S6) | `code/tss/nat26.py` |
| Strong-stability checker (Sect. 5.1, Sect. S5) | `code/tss/fs.py`: `strongly_stable` |

## Contents

| Folder | Content |
|---|---|
| `code/tss/` | Python code of all methods and the experiment drivers (`run_*.py`). Tests: `test_algorithms.py` (Algorithms 1–2 and S2–S3 as stated, reproduction of the stored S1–S2 results), `test_basic.py`, `verify.py` (structural results). |
| `code/tools/` | Theory checks, statistical tests, plotting. |
| `results/` | Raw per-instance CSV files of every experiment, one folder per run, with the commands or scripts of the run where they were kept (see below). |
| `data/` | Public calibration data (2026 percentile tables, regulation). |

## Where each result comes from

The table follows Table S12 of the Supplementary Material (folders below `results/`).

| Article | Results folder(s) |
|---|---|
| Structural checks (Sect. S5) | `rerun_2026-11-04/verify/`, `code/tools/ta_theory_check.py`, `code/tss/test_basic.py`, `code/tss/test_algorithms.py` |
| Tables 2 and 4, Tables S9–S10 (scenarios, quality S1–S4) | `rerun_2026-11-04/ladder_*`, `quality_*`, `tabu_fix/`; S4: `ext_2026-11-09/E1E3_quality_S4_*`; ILP in cut-off form: `cutoff_2026-11-14/cutq_*`; statistics: `unify_2026-11-10/`, `unify_cutoff/` |
| Table 3 (thresholds versus quotas) | `ext_2026-11-09/e10_*`, `E10_tests.csv`; extended moves ("quota+"): `quota_add_2026-12-24/` |
| ILP without starting solution (Sect. 5.3) | `ext_2026-11-09/e11*`; cut-off form: `ilp_cold_2026-12-26/` |
| LNS-ILP (Sect. 5.3), Fig. S1 (anytime) | `lnscut_2026-11-14/`; `ext2_2026-11-09/anytime_*`, `e12_*` |
| Tables S3–S4 (scale, incremental evaluation) | `rerun_2026-11-04/scale_*`, `incr/`; `timing_idle_2026-11-13/` |
| Table S5 (ILP formulations) | `ext2_2026-11-09/b8_*`, `cutoff_2026-11-14/`, `chain_2026-11-11/` |
| Fig. S2, Table S1 (granularity, sensitivity) | `rerun_2026-11-04/gran/`; `unify_2026-11-10/table2_and_sens.py` |
| Fig. 3 (boundary-tie model) | `ext_2026-11-09/e13/`; exact form of eq. (7): `e13_exact_2026-12-29/` |
| Table 5, Sect. S6 (2026 rules) | `rerun_2026-11-04/nat26_*`, `review_2026-11-13/merged/` |
| Tables S14 and S2 (Transfer) | `rerun_2026-11-04/transfer_*`; `review_2026-11-13/` (`E7_delta_*`, `transfer_S1_redo/`); `cutoff_2026-11-14/transfer_cut_*` |
| Table 6 (fixed or budgeted capacity) | `rerun_2026-11-04/e8_*`; `ext_2026-11-09/E14_all.csv`, `e14_*`, `e11_*`; `ext2_2026-11-09/f3e6_*`; `review_2026-11-13/e14lite_*` |
| Sects. S7, S8, S10 (subject combinations, applicant welfare, incentives) | `ext2_2026-11-09/e16_*`, `e15_*`; `review_2026-11-13/manip_*` |
| Table S6 (cost models) | `review_2026-11-13/costsens_*` |
| Multi-start TLS (not reported in the article) | `ext2_2026-11-09/b6_*` |

Seeds: S1–S4 7000+, S5 7100+, S6 7200+; granularity 40000+; sensitivity 50000+; structural checks 30000+; tuning 1000–1009; 2026-rule markets 8000+.

## Environment and usage

Python ≥ 3.11 (results produced with Python 3.13 and NumPy 2.5), packages in `code/tss/requirements.txt` (HiGHS via `highspy` 1.15.1). Exception: the runs of the cut-off form without a starting solution in `results/ilp_cold_2026-12-26/` used HiGHS 1.16.1 on a two-core Linux server (Sect. 5.3 of the article).

```
python3 -m venv .venv && .venv/bin/pip install -r code/tss/requirements.txt
cd code/tss
../../.venv/bin/python test_algorithms.py ../../results   # Algorithms 1-2, S2-S3; reproduces the stored S1-S2 results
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
