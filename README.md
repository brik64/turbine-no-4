![BRIK64. Power: zero. Wind: maybe. The sensor went quiet. The spreadsheet called it calm.](brand/banner.jpg)

# Turbine No. 4

**C · wind energy · BRIK64 reference experiment**

[Run the experiment](#reproduce-the-experiment) · [Test cases](fixtures/cases.json) · [Protocol](docs/PROTOCOL.md) · [Silent Errors](https://github.com/brik64/silent-errors-ai-science) · [BRIK64](https://brik64.tech/)

> A telemetry value can be present in memory and still be absent from the meaning of the measurement.

[![documentation](https://img.shields.io/badge/docs-BRIK64-1D4ED8)](https://docs.brik64.tech)
[![status](https://img.shields.io/badge/status-bounded--reference-0F766E)](experiment.json)

Turbine No. 4 is a reproducible experiment about a deceptively ordinary operation: integrating power samples over a time window. The source is intentionally narrow. It accepts non-negative whole-watt samples, gives every sample the same millisecond interval, and returns an integer number of micro-watt-hours. When a sample is marked invalid, the result stays <code>UNKNOWN</code>. The program does not quietly turn missing telemetry into zero energy.

That boundary is the subject of the experiment. A real monitoring system may have to decide what to do next when data are missing, but that decision belongs to an explicit policy. It should not be smuggled into arithmetic because a default value was convenient.

This repository contains the C source, an independent Python <code>Decimal</code> oracle, synthetic labelled fixtures, a negative control and the comparison protocol. It is a reference-sized project for BRIK64 Logic Engineering. It is not a turbine simulator, telemetry decoder, prediction model, claim about wind farms, or evidence that arbitrary C programs can be extracted automatically.

## TL;DR

- <code>src/integrator.c</code> contains the bounded C contract.
- <code>baseline/reference.py</code> calculates the same frozen cases independently with <code>Decimal</code>.
- <code>fixtures/cases.json</code> contains three labelled checks and one reserved holdout.
- The missing-telemetry case must return <code>UNKNOWN</code>, never a numeric zero.
- The conversion is fixed-point and floors fractional micro-watt-hours.
- The data are synthetic. No operational turbine stream is bundled.
- The <code>pcd/</code> directory is reserved for generated PCDs. There is no hand-authored PCD seed.

Run the local checks:

~~~bash
cc -std=c99 -Wall -Wextra -Werror \
  tests/test_integrator.c -o /tmp/turbine-no-4-test
/tmp/turbine-no-4-test
python3 -m tests.compare
~~~

The expected output is:

~~~text
turbine-no-4: C fixed-point cases PASS
turbine-no-4: 4 labelled cases, Decimal oracle PASS
~~~

The first command compiles the source and checks its observable C behaviour. The second runs the frozen cases through an independent high-precision implementation. Neither command certifies the physical behaviour of a turbine.

## Why this small problem matters

Imagine a technician looking at a maintenance console after a gusty morning. Two samples arrive at 100 W and 300 W. The sample between them has a timestamp, a slot in the packet, and a value of zero. The packet also carries a validity bit saying the sensor did not produce a measurement.

If a pipeline treats that zero as a real reading, the arithmetic is easy. The result looks clean. A downstream chart can draw a line. A report can be generated. The system has produced a number while quietly deleting the fact that the instrument did not know the value.

Turbine No. 4 makes the opposite choice explicit. The first invalid sample ends the integration with <code>UNKNOWN</code>. The numeric field in the result is zero only because there is no energy total to report. That zero is not a measured energy value and must not be interpreted as one.

The distinction is modest in this repository and consequential in an operational system. A numerical routine can preserve a data-quality boundary, or it can erase it. The code should make that decision visible enough to review, test, reconstruct and eventually represent as a Logic Blueprint.

## Purpose and research question

The experiment asks one bounded question:

> Can a small integer-only integration contract preserve its stated unit conversion and its missing-data meaning when compared with an independently written high-precision reference?

The question has three parts:

1. Does the C implementation produce the expected integer micro-watt-hour result for valid windows?
2. Does its floor rule remain visible at a fractional conversion boundary?
3. Does invalid telemetry remain <code>UNKNOWN</code> instead of being folded into a plausible total?

The experiment is deliberately finite. It uses whole watts, one shared interval per window, non-negative inputs and a fixed conversion. The scope lets a reviewer inspect every branch and every fixture without pretending to model an entire turbine.

## The contract

The public source entry point is [src/integrator.c](src/integrator.c).

~~~c
EnergyResult integrate_energy(
    const TelemetrySample *samples,
    size_t count,
    uint32_t interval_ms
);
~~~

<code>TelemetrySample</code> contains a signed 32-bit <code>watts</code> field and a one-byte <code>valid</code> flag. <code>EnergyResult</code> contains a status and an unsigned 64-bit <code>micro_wh</code> field.

The observable rules are:

- A null pointer, an empty window, or a zero interval returns <code>INVALID</code>.
- A sample with <code>valid == 0</code> returns <code>UNKNOWN</code>.
- A negative watt value returns <code>UNKNOWN</code>, because it is outside this input contract.
- Arithmetic overflow returns <code>INVALID</code>.
- Otherwise each watt value is multiplied by the shared interval in milliseconds.
- The conversion uses <code>1 W-ms = 5/18 microWh</code>.
- Fractional micro-watt-hours are rounded down by the fixed-point expression in the C source.

The Python reference states the same contract with <code>Decimal</code> arithmetic and an explicit floor operation. It is intentionally independent of the C implementation. The oracle is a comparison instrument for these fixtures, not a physical model.

## A concrete window

The normal fixture has three valid readings:

~~~json
{
  "interval_ms": 1000,
  "samples": [
    {"watts": 100, "valid": true},
    {"watts": 200, "valid": true},
    {"watts": 300, "valid": true}
  ]
}
~~~

The accumulated watt-milliseconds are 600000 W-ms. Applying the declared conversion gives 600000 × 5 ÷ 18 = 166666.666... The contract floors that value and returns <code>166666</code> micro-watt-hours.

The exact conversion boundary contains one sample of 18 W for 1000 ms. That gives 18 × 1000 × 5 ÷ 18 = 5000. This separates an exact case from the fractional normal window.

![A technician inspecting a wind-turbine instrument panel inside a nacelle](docs/figures/field.jpg)

*The instrument can report zero watts. A broken connection can leave the same zero in memory. The validity flag tells the reader which happened.*

## The negative control

The negative control uses two valid samples around a sample that carries a numeric zero and <code>valid: false</code>:

~~~json
{
  "interval_ms": 1000,
  "samples": [
    {"watts": 100, "valid": true},
    {"watts": 0, "valid": false},
    {"watts": 300, "valid": true}
  ]
}
~~~

The expected result is <code>{"status":"UNKNOWN","micro_wh":0}</code>. The numeric field is zero because no total is reported. The status carries the meaning. The test catches an implementation that ignores validity and returns a numeric integral.

The comparison suite also includes a deliberate unit disagreement. One watt for one millisecond is not one micro-watt-hour under this contract. The conversion remains visible in the test rather than being left to intuition.

### Change one bit

Keep all three watt readings. Flip only the middle validity flag. Run this from the repository root with a C99 compiler.

```sh
out=$(mktemp -d)
cc -std=c99 -Wall -Wextra -Werror -x c -o "$out/check" - <<'C'
#include <assert.h>
#include <stdio.h>
#include "src/integrator.c"
int main(void) {
    TelemetrySample window[] = {{100,1}, {0,0}, {300,1}};
    EnergyResult gap = integrate_energy(window, 3, 1000);
    window[1].valid = 1;
    EnergyResult calm = integrate_energy(window, 3, 1000);
    assert(gap.status == ENERGY_UNKNOWN);
    assert(calm.status == ENERGY_OK && calm.micro_wh == 111111);
    puts("Missing reading: UNKNOWN. Measured zero: 111111 microWh.");
    return 0;
}
C
"$out/check"
```

A measured zero contributes nothing to the sum. A missing reading changes whether we can report the sum at all.

## Method

The repository separates the candidate, the oracle, the fixtures and the acceptance harness.

### Candidate

<code>src/integrator.c</code> is a compact integer implementation. It accumulates watt-milliseconds in an unsigned 64-bit value and checks for overflow before each addition. The result is a pair consisting of a status and a fixed-point integer.

### Independent reference

<code>baseline/reference.py</code> uses Python <code>Decimal</code> values to calculate the conversion. It rejects the same empty, invalid and missing-data conditions. Its implementation is kept separate so that a mistake copied from the candidate does not automatically make the comparison pass.

### Frozen fixtures

<code>fixtures/cases.json</code> records the inputs and expected outputs. The file contains <code>steady_window</code>, <code>conversion_boundary</code>, <code>missing_is_unknown</code> and <code>holdout_window</code>. The values are synthetic and labelled. The holdout makes it possible to distinguish a routine comparison from a test that only repeats the most familiar example.

### Acceptance harness

<code>tests/test_integrator.c</code> includes the source directly and checks the public result for valid, exact, missing and invalid input. <code>tests/compare.py</code> loads the same fixtures through the Python oracle and asserts that each expected object is reproduced.

The C test observes the candidate. The Python test independently evaluates the fixtures. A future integration run can compare both result sets and attach their hashes to a BRIK64 evidence pack.

![A complete window yields 166666 microWh. A missing middle reading leaves energy unknown.](docs/figures/results.svg)

The chart is a visual index of the labelled fixture outcomes. The JSON file and test programs remain authoritative.

## What the current result says

The local reference checks pass for all four labelled fixtures.

| Case | Expected status | Expected value | Evidence |
|---|---:|---:|---|
| <code>steady_window</code> | <code>OK</code> | <code>166666</code> microWh | C and <code>Decimal</code> oracle |
| <code>conversion_boundary</code> | <code>OK</code> | <code>5000</code> microWh | C and <code>Decimal</code> oracle |
| <code>missing_is_unknown</code> | <code>UNKNOWN</code> | <code>0</code> as an unreported total | C and <code>Decimal</code> oracle |
| <code>holdout_window</code> | <code>OK</code> | <code>486111</code> microWh | <code>Decimal</code> fixture check |

The C test additionally checks null input, an empty count and a zero interval as <code>INVALID</code>. The Python comparison checks the intentional conversion disagreement. The acceptance notes in [tests/README.md](tests/README.md) describe the negative control and the overflow/invalid-input boundary.

Passing these checks means that the bounded source and the independent reference agree for the frozen inputs. It does not mean that every possible input, compiler, architecture or physical sensor behaves correctly.

## Source and provenance boundary

The experiment records a candidate source reference in [data/README.md](data/README.md). No operational turbine telemetry is included. All executable samples in <code>fixtures/</code> are synthetic, labelled data.

If a licensed data import is added later, the repository must record the retrieval date, source revision and licence, content hash, train and holdout split, treatment of missing values, and exact conversion and unit contract. Until that work is done, references to wind energy describe the domain of the example. They are not claims about a particular manufacturer, farm, sensor or production monitoring platform.

## Relationship to BRIK64

BRIK64 treats this repository as a small Logic Engineering specimen. The point is to make the decisions in a program explicit before an agent or engineer relies on them:

1. Define the input and unit contract.
2. Preserve the validity decision as a first-class outcome.
3. Compare the implementation with an independently written reference.
4. Generate a Logic Blueprint from the reviewed source when the supported extractor profile applies.
5. Keep the PCD, evidence and source revision traceable.

The <code>pcd/</code> directory is reserved for generated PCDs and signed Blueprint metadata. It contains no hand-written seed or precomputed result in this experiment. A future BRIK64 extraction should show the conversion path, the validity branch, the overflow guard and the output status as a circuit of reviewed operations.

The current repository does not claim that the C program has already been converted into a complete production Blueprint. It provides the source, fixtures and independent comparison needed to make that next step auditable.

## AI agents are welcome, within the contract

An AI coding agent can inspect this repository, explain the fixed-point conversion, propose a patch and run the checks. It should preserve the contract while doing so. A change that replaces <code>UNKNOWN</code> with zero may compile and make a chart look smoother, but it changes the meaning of the system.

Agents working here should:

- read <code>docs/PROTOCOL.md</code> before changing the source;
- keep synthetic data labelled;
- preserve the negative control;
- run the C and Python checks after every semantic change;
- explain changes to units, validity, overflow and rounding;
- avoid presenting this bounded profile as general C extraction or turbine certification.

## Reproduce the experiment

Requirements are a C99 compiler with warnings enabled and Python 3 with the standard-library <code>decimal</code> module.

~~~bash
cc -std=c99 -Wall -Wextra -Werror \
  tests/test_integrator.c -o /tmp/turbine-no-4-test
/tmp/turbine-no-4-test
python3 -m tests.compare
~~~

Inspect the contract with:

~~~bash
sed -n '1,240p' src/integrator.c
sed -n '1,240p' baseline/reference.py
cat fixtures/cases.json
cat docs/PROTOCOL.md
~~~

Do not edit generated PCDs or treat a passing local fixture as evidence for production deployment. Keep a new run's compiler version, Python version, source revision, fixture hash and output receipts with the resulting evidence pack.

## Inspect with BRIK64 CLI v0.1.9

The supported BRIK64 v0.1.9 profile can extract the reviewed telemetry decision from this repository:

```bash
brik64 extract . --out ../turbine-no-4-blueprint
```

Review `logic.mmd` and `report.json`. Keep `eva-library.json` beside the PCDs. Add `--validate` when you want the closed PCD cases checked by the hosted validator:

```bash
brik64 extract . --out ../turbine-no-4-validation --validate
```

The extraction profile is bounded to the fixed-point integration decision represented by `src/integrator.c`. It does not claim general C coverage, physical turbine modelling or operational telemetry analysis. Workspace is the preferred place to review the visual Blueprint. The v0.1.9 review contract uses Markdown, Mermaid and JSON as its agent-facing outputs.

The [v0.1.9 comparison](docs/RELEASE-COMPARISON.md) records new circuit hashes and unchanged verdicts for the five cases.

## v0.1.8 evidence baseline

The baseline source revision is `ed33f7b`, evaluated with CLI v0.1.8 and the `c-energy-v1` profile. The run produced five PCD cases and five PASS results across the valid and invalid-input boundaries. See the [per-case results and PCD hashes](docs/RELEASE-COMPARISON.md).

For each future version, record the source revision, CLI and engine versions, profile name, fixture and source hashes, every PCD hash, expected and observed values, verdicts, skipped cases and the comparison with the previous baseline. If the result is unchanged, record that explicitly. If extraction improves or a case becomes unsupported, record the change and its reason.

## Fork and experiment

This repository is a bounded reference for learning, comparison and Logic Blueprint experiments. Fork it freely and keep your own research branch. The project does not run an open collaboration programme or promise to merge upstream changes.

Run the local checks from the repository root:

```bash
cc -std=c99 -Wall -Wextra -Werror \
  tests/test_integrator.c -o /tmp/turbine-no-4-test
/tmp/turbine-no-4-test
python3 -m tests.compare
```

When a fork changes the C source, Python oracle, fixture, units, rounding or validity rule, record the commit, runtime, fixture hash, expected results and observed results. Keep the invalid-telemetry negative control and reserved holdout visible. Do not add credentials, personal data, operational telemetry, unlicensed material or hand-written PCDs described as generated.

Useful fork experiments include adding a labelled boundary case, writing an independent oracle, comparing a new CLI extraction profile, or checking how a missing sample remains `UNKNOWN`. A broader C claim requires a new profile and new evidence. An upstream pull request is optional and may be declined when it falls outside this narrow reference scope.

For AI-assisted changes, review the complete diff and run the local commands before drawing a conclusion. Read [CONTRIBUTING.md](CONTRIBUTING.md) for the repository rules and [SECURITY.md](SECURITY.md) for private reports.

## Where this applies

The pattern in this experiment is useful wherever a pipeline must distinguish “a measured zero” from “no measurement available”. The examples include telemetry, counters, financial ledgers and batch processing. The repository does not claim that the same numeric contract is correct in those domains. It demonstrates a method for making a domain decision explicit and testable.

## Scope and limitations

This project intentionally leaves several questions open:

- It has no physical turbine model, sensor transport, timestamp decoder or calibration layer.
- It assumes one shared interval for every sample in a window.
- It accepts whole non-negative watts only.
- It uses a bounded integer conversion and floor rounding.
- It does not infer a value for missing telemetry.
- It does not claim support for arbitrary C syntax or semantics.
- It does not claim safety, reliability or compliance of an operational turbine.
- It does not provide production data, performance benchmarks or field validation.
- It does not yet contain a generated PCD as a claim-bearing artifact.

These are boundaries of the experiment, not footnotes to be removed. Keeping them visible is part of the evidence.

## Project map

| Path | Role |
|---|---|
| [src/integrator.c](src/integrator.c) | Bounded integer candidate |
| [baseline/reference.py](baseline/reference.py) | Independent <code>Decimal</code> oracle |
| [fixtures/cases.json](fixtures/cases.json) | Frozen labelled inputs and outputs |
| [tests/test_integrator.c](tests/test_integrator.c) | C acceptance and invalid-input checks |
| [tests/compare.py](tests/compare.py) | Oracle comparison and unit guard |
| [docs/PROTOCOL.md](docs/PROTOCOL.md) | Contract, negative control and evidence rules |
| [data/README.md](data/README.md) | Provenance and licensing boundary |
| [pcd/README.md](pcd/README.md) | Reserved generated-artifact location |
| [docs/turbine-no-4.svg](docs/turbine-no-4.svg) | Existing synthetic telemetry illustration |

## Tracking and acknowledgements

The local <code>TelemetrySample</code> definition is the experiment's ABI. No platform ABI claim is made.

The source boundary points to the [IEA Wind Task 51 information portal](https://iea-wind.org/task51/task51-information-portal/benchmarks/) as a possible domain reference. No data are copied from that portal into this repository.

## License

Source, documentation and synthetic fixtures in this repository are available under the [Apache License 2.0](LICENSE), except for separately credited third-party material. The field photograph and cover are authored illustrations. If a future revision adds external material, its source, licence, retrieval date and hash belong in the repository.

## What comes next

The next useful step is a source-to-PCD review for this exact contract. It should show how <code>valid</code> controls the <code>UNKNOWN</code> branch, how multiplication and overflow compose, how <code>5/18</code> is represented, where floor rounding occurs, and how the final status and integer value are emitted.

The review should run on the frozen source and fixtures, preserve the current evidence and compare the resulting receipts with the independent oracle. Broader C extraction, variable intervals, signed energy semantics, physical calibration and operational telemetry belong in separate profiles with their own contracts.

Turbine No. 4 stops before those claims. It gives a future agent a small circuit to explain, a negative control it cannot ignore and enough evidence for another engineer to reproduce the result.

---

BRIK64 · Logic Engineering for software whose decisions need to remain inspectable.

---

*The cover and field scene are AI-generated illustrations. The chart uses the synthetic values in [the project fixtures](fixtures/cases.json).*
