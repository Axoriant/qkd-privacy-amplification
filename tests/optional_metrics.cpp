#include "qkd/cellular.hpp"
#include "qkd/metrics.hpp"
#include <cassert>
#include <stdexcept>
#include <iostream>
int main() {
  qkd::Cellular method({1280, 0.125, 113, 12345});
  qkd::MetricsOptions o;
  o.sac_trials = 0; o.bic_trials = 0; o.buc_trials = 0; o.time_reps = 3;
  auto a = qkd::evaluate(method, o);
  assert(a.sac_percent == 0.0);
  assert(a.bic_mean_abs_rho == 0.0);
  assert(a.buc_chi2_per_df == 0.0);
  assert(a.median_ms > 0.0);
  o.time_reps = 0; o.sac_trials = 3;
  a = qkd::evaluate(method, o);
  assert(a.sac_percent >= 0.0 && a.sac_percent <= 100.0);
  assert(a.median_ms == 0.0);
  o.sac_trials = 0;
  bool threw = false;
  try { (void)qkd::evaluate(method, o); }
  catch (const std::invalid_argument&) { threw = true; }
  assert(threw);
  o.bic_trials = 2;
  a = qkd::evaluate(method, o);
  assert(a.bic_mean_abs_rho >= 0.0);
  o.bic_trials = 0; o.buc_trials = 2;
  a = qkd::evaluate(method, o);
  assert(a.buc_chi2_per_df >= 0.0);
  std::cout << "optional metrics PASS\n";
}
