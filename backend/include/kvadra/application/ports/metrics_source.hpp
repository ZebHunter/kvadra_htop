#pragma once

#include "kvadra/application/sample.hpp"

#include <optional>

namespace kvadra::application::ports {

class IMetricsSource {
 public:
  virtual ~IMetricsSource() = default;
  virtual std::optional<SystemRawSample> read_sample() = 0;
};

}
