#include "kvadra/adapters/http/http_server.hpp"
#include "kvadra/adapters/proc/proc_metrics_source.hpp"
#include "kvadra/application/metrics_collector.hpp"
#include "kvadra/bootstrap/static_root.hpp"
#include "kvadra/config.hpp"

#include <csignal>
#include <cstdlib>

namespace {

kvadra::adapters::http::HttpServer* g_http_server = nullptr;

void on_signal(int) {
  if (g_http_server != nullptr) {
    g_http_server->stop();
  }
}

kvadra::HttpConfig make_http_config(int argc, char** argv) {
  kvadra::HttpConfig config;
  config.static_root = kvadra::bootstrap::resolve_static_root(argv[0], argc, argv);

  if (argc >= 2) {
    const long port = std::strtol(argv[1], nullptr, 10);
    if (port > 0 && port < 65536) {
      config.port = static_cast<std::uint16_t>(port);
    }
  }
  return config;
}

} 

int main(int argc, char** argv) {
  std::signal(SIGINT, on_signal);
  std::signal(SIGTERM, on_signal);

  kvadra::adapters::proc::ProcMetricsSource metrics_source;
  kvadra::application::MetricsCollector collector(metrics_source, kvadra::MonitorConfig{});

  const kvadra::HttpConfig http_config = make_http_config(argc, argv);
  kvadra::adapters::http::HttpServer http_server(http_config, collector);

  g_http_server = &http_server;
  http_server.run();
  g_http_server = nullptr;

  return 0;
}
