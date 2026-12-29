# Boundary-tie model, exact probability (article, eq. (7) and Fig. 3)

    python e13_exact.py ../ext_2026-11-09/e13/e13_model.csv     # writes e13_model_exact.csv

Adds the column `pred_no_ssm_exact` = 1 - prod_h (1 - exp(-lambda_h g)) / (lambda_h g). The column `pred_no_ssm`
is the earlier approximation 1 - prod_h max(0, 1 - lambda_h g / 2). All other columns are unchanged.
