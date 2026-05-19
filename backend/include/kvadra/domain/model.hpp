#pragma once

#include <array>
#include <cstdint>
#include <string>
#include <vector>

namespace kvadra::domain {

struct ProcessRow {
  std::int32_t pid = 0;
  std::string name;
  char state = '?';
  double cpu_percent = 0.0;
  std::uint64_t rss_kb = 0;
};

struct SystemSnapshot {
  std::array<double, 3> load_avg{0.0, 0.0, 0.0};
  double mem_total_kb = 0.0;
  double mem_used_kb = 0.0;
  double cpu_total_percent = 0.0;
  std::vector<ProcessRow> processes;
};

}
