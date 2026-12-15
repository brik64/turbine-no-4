import json
from pathlib import Path
from baseline.reference import reference

cases = json.loads((Path(__file__).parent.parent / "fixtures/cases.json").read_text())
for case in cases:
    actual = reference(case["samples"], case["interval_ms"])
    assert actual == case["expected"], case["id"]
assert reference([{"watts": 1, "valid": True}], 1)["micro_wh"] != 1, "deliberate unit disagreement must remain visible"
print(f"turbine-no-4: {len(cases)} labelled cases, Decimal oracle PASS")
