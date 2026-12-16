# Release comparison · turbine-no-4

## v0.1.9 · New circuit representation, unchanged outcomes

[Source revision](https://github.com/brik64/turbine-no-4/tree/24c1866a154645ddf46be6cc2b6f011d8f443eb6) · [Signed CLI](https://github.com/brik64/brik64/releases/tag/v0.1.9) · Profile `c-energy-v1` · Workspace checked 2026-12-16T05:30:31.819Z

We ran the public macOS arm64 CLI on the pinned checkout and validated the same five cases in Workspace. Compared with v0.1.8 on that checkout, all five PCD hashes changed as the decisions moved to monomer circuits with explicit EVA composition. Inputs, expected integers, observed values and verdicts stayed the same. The profile did not gain or lose cases.

| Case | Expected | Observed | CLI | Workspace | PCD SHA-256 |
| --- | ---: | ---: | --- | --- | --- |
| `steady_window` | 166666 | 166666 | PASS | PASS | `2a00cb1ee2064e7f1f43788e1f6acd0a9a77e38f49f916c06046d31746e48be0` |
| `conversion_boundary` | 5000 | 5000 | PASS | PASS | `00f9460ea28c105c8abe35a1248ded391674500fb660bdfec8cb425c1901187b` |
| `missing_is_unknown` | -1 | -1 | PASS | PASS | `a52b52bcfd27fa70be43608af8bb98ba924eede6ca3de32fa465c01d34dd7b9a` |
| `holdout_window` | 486111 | 486111 | PASS | PASS | `ba7c051bdca62e075c9e9862bff290cc7d1e69d0c792a3234b1c745c3c6781d7` |
| `valid_zero` | 0 | 0 | PASS | PASS | `caef1afa0af6ea0d0d287ef26e9e6073bc4ccfffd9af6076886f68c90a95f8fd` |

All five CLI hashes matched the saved Workspace receipts. Compare cases by source revision, case ID and expectation. Different cases can share the same circuit. A verdict applies only to the tested input. The hosted receipts did not identify a specific engine binary.

- Blueprint SHA-256 `e5177ae5007feaca313692f11fe3e4a14ce5213af3aaaf98bf2d416a91c608c7`
- EVA library SHA-256 `2c06ad237836b69859e32369adb4527076d0273a07e75b1ff681721ce02f7a8f`
- Skipped cases: 0. Files outside the profile: 1 (`tests/test_integrator.c`).

## v0.1.8 · first extraction baseline

[Source](https://github.com/brik64/turbine-no-4/tree/ed33f7ba327c0dac2fa7c7e60724ce0b99cb4870) · [CLI](https://github.com/brik64/brik64/releases/tag/v0.1.8) · profile `c-energy-v1`

The signed macOS arm64 CLI and Workspace produced matching case hashes and outcomes for this profile. PASS means the observed integer matched the case expectation. A missing sample is encoded as −1. A measured zero is encoded as 0. Both checks should pass.

| Case | Expected | Observed | Verdict | PCD SHA-256 |
| --- | ---: | ---: | --- | --- |
| steady_window | 166666 | 166666 | PASS | `09f5d4d98f0383f454eec1d9d7dae9c119d78b8ab4188d7392e4e732bfe4307e` |
| conversion_boundary | 5000 | 5000 | PASS | `d64d8dc8743d1ea5f5205b2c174d1f9ab407ccee366478d50c9d729b340dfe99` |
| missing_is_unknown | -1 | -1 | PASS | `f36f384e49cf258c21896de59a31ab428055e3a9a23d173b9ec8792cc0377807` |
| holdout_window | 486111 | 486111 | PASS | `4b386e1261769f2fe19af5df730e85e65c41eb7e926a962d74d9c42056a1716e` |
| valid_zero | 0 | 0 | PASS | `b86939c75e6ced26606714603663e9e9a6b003bd25c54d72329976e0865673b1` |

Source digest `43386ed20be488bad5229b764ec7afc3c100a2decaff5b0fdc347711241b9d9d`

Case contract digest `620a6d3b7df7e0ea2f44d43367572359ee1416bbee389c7f2b8801247d0e14ff`

## Next run

Append the date, release, engine identity, source commit, profile, unsupported paths and per-case CLI and Workspace evidence. Keep the table above intact. Repeat both versions on identical inputs if the source or contract changes. Record unchanged results explicitly. Investigate any changed hash, lost case or new decision before classifying a regression or improvement.

For each available emission target, keep the PCD digest, compiler and runtime versions, generated code digest and independent tests. Report unsupported paths, build errors, runtime failures and counterexamples. A match on a closed case only establishes that case.
