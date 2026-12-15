#include <assert.h>
#include <stdio.h>
#include "../src/integrator.c"

int main(void) {
  TelemetrySample steady[] = {{100,1},{200,1},{300,1}};
  EnergyResult a = integrate_energy(steady, 3, 1000);
  assert(a.status == ENERGY_OK && a.micro_wh == 166666);
  TelemetrySample boundary[] = {{18,1}};
  EnergyResult b = integrate_energy(boundary, 1, 1000);
  assert(b.status == ENERGY_OK && b.micro_wh == 5000);
  TelemetrySample missing[] = {{100,1},{0,0},{300,1}};
  EnergyResult c = integrate_energy(missing, 3, 1000);
  assert(c.status == ENERGY_UNKNOWN && c.micro_wh == 0);
  assert(integrate_energy(NULL, 0, 1000).status == ENERGY_INVALID);
  assert(integrate_energy(steady, 3, 0).status == ENERGY_INVALID);
  puts("turbine-no-4: C fixed-point cases PASS");
  return 0;
}
