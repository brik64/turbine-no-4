from decimal import Decimal, ROUND_FLOOR

def reference(samples, interval_ms):
    if not samples or interval_ms <= 0:
        return {"status": "INVALID", "micro_wh": 0}
    if any((not sample["valid"]) or sample["watts"] < 0 for sample in samples):
        return {"status": "UNKNOWN", "micro_wh": 0}
    watt_ms = sum(Decimal(sample["watts"]) * Decimal(interval_ms) for sample in samples)
    micro_wh = (watt_ms * Decimal(5) / Decimal(18)).to_integral_value(rounding=ROUND_FLOOR)
    return {"status": "OK", "micro_wh": int(micro_wh)}
