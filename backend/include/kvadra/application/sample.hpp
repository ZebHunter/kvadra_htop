#pragma once

#include <array>
#include <cstdint>
#include <string>
#include <vector>

namespace kvadra::application {

struct CpuSample {
  std::uint64_t total_jiffies = 0;
  std::uint64_t idle_jiffies = 0;
};

struct ProcessCpuSample {
  std::int32_t pid = 0;
  std::string name;
  char state = '?';
  std::uint64_t utime = 0;
  std::uint64_t stime = 0;
  std::uint64_t rss_kb = 0;
};

struct SystemRawSample {
  CpuSample cpu;
  std::array<double, 3> load_avg{0.0, 0.0, 0.0};
  double mem_total_kb = 0.0;
  double mem_used_kb = 0.0;
  std::vector<ProcessCpuSample> processes;
};

} 
