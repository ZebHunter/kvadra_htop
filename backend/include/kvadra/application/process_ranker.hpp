#pragma once

#include "kvadra/domain/model.hpp"

#include <cstddef>
#include <cstdint>
#include <vector>

namespace kvadra::application {

struct RankedProcess {
  domain::ProcessRow row;
  std::uint64_t cpu_ticks_delta = 0;
};

std::vector<domain::ProcessRow> select_top_by_cpu(std::vector<RankedProcess> ranked,
                                                  std::size_t limit);

}
