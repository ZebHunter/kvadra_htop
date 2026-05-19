#pragma once

#include "kvadra/application/ports/metrics_source.hpp"
#include "kvadra/config.hpp"
#include "kvadra/domain/model.hpp"

#include <optional>

namespace kvadra::application {

class MetricsCollector {
 public:
  MetricsCollector(ports::IMetricsSource& source, MonitorConfig config);

  domain::SystemSnapshot sample();

 private:
  ports::IMetricsSource& source_;
  MonitorConfig config_;
  bool has_baseline_ = false;
  SystemRawSample baseline_{};
};

} 
