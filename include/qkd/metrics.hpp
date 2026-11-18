#pragma once
#include "qkd/processor.hpp"
#include <cstdint>
#include <string>
namespace qkd {
struct MetricsOptions {
 int sac_trials=20, bic_trials=20, buc_trials=20, time_reps=10;
 std::uint64_t seed=0xA5A5A5A512345678ULL;
};
struct MetricsResult {
 double sac_percent=0;
 double bic_mean_abs_rho=0;
 double buc_chi2_per_df=0;
 double median_ms=0;
};
// Diagnostic metrics, not strict SAC/BIC proofs or NIST STS.
// Any test count may be zero to skip that test; at least one count must be positive.
// Values in skipped MetricsResult fields are zero and must not be reported as measurements.
MetricsResult evaluate(const Processor& method,const MetricsOptions& options);
// Write repeated output vectors to a byte-packed file for an external NIST STS runner.
void export_nist_stream(const Processor& method,const std::string& path,int sequences,std::uint64_t seed);
}
