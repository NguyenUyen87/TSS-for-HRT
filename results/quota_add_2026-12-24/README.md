# Quota-space search with seat-adding moves (article, Sect. 5.2, "Extended moves", Table 3 "quota+")

Run from this folder (Linux; on macOS use `clang++ -std=c++17` and include the standard headers instead of `bits/stdc++.h`):

    g++ -O3 -march=native -o qf ../../code/tss/qsearch_add.cpp
    python dump_instances.py      # writes the instances of gen_admission as text files to inst/
    python run.py tune            # development seeds 1000-1009, grid of run_exp.py tune -> tune.csv, best.csv
    python run.py final           # S1-S4 -> qadd.csv
    python analyze.py             # means, wins/ties/losses, Holm-adjusted Wilcoxon tests

`qsearch_add.cpp` is a C++ version of `qsearch` in `code/tss/ext.py`; argument 4 (0/1) switches the seat-adding moves on.
Without them, best-improvement local search reproduced the stored values, evaluation counts and feasible shares of
`e10_*.csv` on all 164 instance-objective pairs checked (S1-S3 and three seeds of S4). That check used a version that
evaluated every quota vector from scratch; this version evaluates incrementally and returned identical results.
Every final solution is checked for strong stability inside the program.
