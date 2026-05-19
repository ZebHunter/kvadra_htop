#pragma once

#include "kvadra/application/ports/metrics_source.hpp"

namespace kvadra::adapters::proc {

class ProcMetricsSource final : public application::ports::IMetricsSource {
 public:
  std::optional<application::SystemRawSample> read_sample() override;
};

}
