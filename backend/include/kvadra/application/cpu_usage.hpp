#pragma once

#include "kvadra/application/sample.hpp"

namespace kvadra::application {

struct CpuUsageDelta {
  std::uint64_t total_delta = 0;
  std::uint64_t idle_delta = 0;
  double total_percent = 0.0;
};

CpuUsageDelta compute_cpu_usage(const CpuSample& current, const CpuSample& previous);

double compute_process_cpu_percent(std::uint64_t process_ticks_delta,
                                   std::uint64_t total_cpu_delta,
                                   long processor_count);

} 
