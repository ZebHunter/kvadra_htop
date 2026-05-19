#pragma once

#include "kvadra/application/metrics_collector.hpp"
#include "kvadra/config.hpp"

namespace kvadra::adapters::http {

class HttpServer {
 public:
  HttpServer(HttpConfig config, application::MetricsCollector& collector);

  HttpServer(const HttpServer&) = delete;
  HttpServer& operator=(const HttpServer&) = delete;

  void run();
  void stop();

 private:
  HttpConfig config_;
  application::MetricsCollector& collector_;
};

}
