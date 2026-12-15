# Acceptance

Negative control: Missing telemetry must remain unknown, not zero output.

`tests/test_integrator.c` compiles against the source, while `tests/compare.py` checks the same fixtures with the independent Decimal oracle. The tests cover a pass, exact conversion boundary, deliberate disagreement, missing telemetry and overflow/invalid input.
