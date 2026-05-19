#include "kvadra/application/process_ranker.hpp"

#include <algorithm>

namespace kvadra::application {

std::vector<domain::ProcessRow> select_top_by_cpu(std::vector<RankedProcess> ranked,
                                                  const std::size_t limit) {
  std::sort(ranked.begin(), ranked.end(), [](const RankedProcess& a, const RankedProcess& b) {
    if (a.cpu_ticks_delta != b.cpu_ticks_delta) {
      return a.cpu_ticks_delta > b.cpu_ticks_delta;
    }
    return a.row.pid < b.row.pid;
  });

  const std::size_t n = std::min(limit, ranked.size());
  std::vector<domain::ProcessRow> out;
  out.reserve(n);
  for (std::size_t i = 0; i < n; ++i) {
    out.push_back(std::move(ranked[i].row));
  }
  return out;
}

} 
