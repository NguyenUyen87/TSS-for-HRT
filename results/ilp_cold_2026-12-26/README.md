# Integer program (1)-(3) without a starting solution (article, Sect. 5.3)

MinSum-Cost on the first ten S4 instances (seeds 7000-7009), 900 s per instance, one HiGHS thread.
Run on a two-core Linux server with HiGHS 1.16.1, two runs in parallel (the other ILP results use HiGHS 1.15.1).

    python cold.py cost 7000      # one instance; appends to cold_rerun.csv

`cold.csv`: TLS value, final ILP value, dual bound, time, strong-stability check. `log_cost_*.txt`: HiGHS logs
(the time at which the ILP first reaches the TLS value is read from them).
