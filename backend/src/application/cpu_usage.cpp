#include "kvadra/application/cpu_usage.hpp"

#include <algorithm>
#include <cmath>

namespace kvadra::application {

namespace {

std::uint64_t saturating_sub(std::uint64_t a, std::uint64_t b) {
  return a > b ? a - b : 0;
}

} 

CpuUsageDelta compute_cpu_usage(const CpuSample& current, const CpuSample& previous) {
  CpuUsageDelta out{};
  out.total_delta = saturating_sub(current.total_jiffies, previous.total_jiffies);
  out.idle_delta = saturating_sub(current.idle_jiffies, previous.idle_jiffies);
  if (out.total_delta > 0) {
    const double idle_ratio =
        static_cast<double>(out.idle_delta) / static_cast<double>(out.total_delta);
    out.total_percent = std::clamp(100.0 * (1.0 - idle_ratio), 0.0, 100.0);
  }
  return out;
}

double compute_process_cpu_percent(const std::uint64_t process_ticks_delta,
                                   const std::uint64_t total_cpu_delta,
                                   const long processor_count) {
  if (total_cpu_delta == 0 || processor_count < 1) {
    return 0.0;
  }
  const double pct = 100.0 * static_cast<double>(process_ticks_delta) *
                     static_cast<double>(processor_count) /
                     static_cast<double>(total_cpu_delta);
  return std::min(pct, static_cast<double>(processor_count) * 100.0);
}

} 
