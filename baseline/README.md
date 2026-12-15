# Independent baseline

Compare per-window integrals against an independent high-precision implementation.

`baseline/reference.py` uses Python `Decimal` to calculate the same physical conversion independently of the C integer implementation. It is an oracle for the frozen fixtures, not a model of turbine physics.
