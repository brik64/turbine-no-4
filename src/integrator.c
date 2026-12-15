#include <stdint.h>
#include <stddef.h>
#include <limits.h>

/* A bounded, integer-only integration contract. watts is an observed whole-W
 * telemetry value and interval_ms is shared by the window. */
typedef struct { int32_t watts; uint8_t valid; } TelemetrySample;
typedef enum { ENERGY_OK = 0, ENERGY_UNKNOWN = 1, ENERGY_INVALID = 2 } EnergyStatus;
typedef struct { EnergyStatus status; uint64_t micro_wh; } EnergyResult;

EnergyResult integrate_energy(const TelemetrySample *samples, size_t count, uint32_t interval_ms) {
  if (samples == NULL || count == 0 || interval_ms == 0) return (EnergyResult){ ENERGY_INVALID, 0 };
  uint64_t watt_ms = 0;
  for (size_t i = 0; i < count; i++) {
    if (!samples[i].valid || samples[i].watts < 0) return (EnergyResult){ ENERGY_UNKNOWN, 0 };
    uint64_t watts = (uint32_t)samples[i].watts;
    if (watts > UINT64_MAX / interval_ms || watt_ms > UINT64_MAX - watts * interval_ms) return (EnergyResult){ ENERGY_INVALID, 0 };
    watt_ms += watts * interval_ms;
  }
  /* 1 W-ms = 5/18 microWh. Integer floor is part of the protocol. */
  return (EnergyResult){ ENERGY_OK, (watt_ms / 18u) * 5u + ((watt_ms % 18u) * 5u) / 18u };
}
