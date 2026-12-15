# Turbine No. 4

**C | Wind energy | private reference experiment**

Turbine No. 4 demonstrates a bounded fixed-point integration contract over synthetic wind-turbine telemetry. It sums whole-watt samples over a shared millisecond interval and returns integer micro-watt-hours. Missing samples remain `UNKNOWN`; they are never silently treated as zero.

![Synthetic telemetry window](docs/turbine-no-4.svg)

## What is runnable

The source contract is `src/integrator.c`. `baseline/reference.py` is an independent `Decimal` oracle. `fixtures/cases.json` freezes three checks and one reserved holdout. Run both checks with:

```bash
cc -std=c99 -Wall -Wextra -Werror tests/test_integrator.c -o /tmp/turbine-no-4-test
/tmp/turbine-no-4-test
python3 -m tests.compare
```

The arithmetic is intentionally narrow. It is not a turbine simulator, a telemetry decoder or evidence for C generally. The data are synthetic and labelled.

## Layout

- Source entrypoint: `src/integrator.c`
- `data/`: provenance and licensing boundary; `fixtures/`: labelled sample and holdout
- `baseline/`: independent reference; `pcd/`: reserved for generated artifacts
- `tests/`: negative control and acceptance; `docs/`: scope, protocol and visual

Tracking: [BRIK64-313](https://linear.app/brik64/issue/BRIK64-313/c-perfil-de-entrada-con-abi-y-semantica-acotadas). The ABI is the local `TelemetrySample` contract; no platform ABI claim is made.
