# Turbine No. 4: experiment

## Question and bounded contract

Estimate energy from wind-turbine telemetry with a bounded fixed-point implementation.

Current scope is non-negative whole-watt samples with a shared millisecond interval and integer micro-watt-hour output. Missing samples return `UNKNOWN`.

## Reference

Compare per-window integrals against an independent high-precision implementation.

## Negative control

Missing telemetry must remain unknown, not zero output.

Pin runtime, source, input hashes, tolerances and observable obligations before measurement. Retain all unresolved obligations in the denominator. Compare source evolution against generated PCD with independent references and a holdout. Record CLI/motor versions and per-case outcomes. No manually authored PCD or fallback to the original for claimed automated coverage. No universal claims. The contract is not a physical turbine model or a general C profile.
