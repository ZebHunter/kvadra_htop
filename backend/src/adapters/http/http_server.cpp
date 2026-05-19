#include "kvadra/adapters/http/http_server.hpp"

#include "kvadra/adapters/http/metrics_json.hpp"

#include <httplib.h>

#include <atomic>
#include <iostream>

namespace {

std::atomic<httplib::Server*> g_active_server{nullptr};

} 

namespace kvadra::adapters::http {

HttpServer::HttpServer(HttpConfig config, application::MetricsCollector& collector)
    : config_(std::move(config)), collector_(collector) {}

void HttpServer::run() {
  httplib::Server server;
  g_active_server.store(&server);

  server.Get("/api/metrics", [this](const httplib::Request&, httplib::Response& response) {
    const domain::SystemSnapshot snapshot = collector_.sample();
    response.set_content(serialize_metrics_json(snapshot), "application/json; charset=utf-8");
    response.set_header("Cache-Control", "no-store");
  });

  if (!config_.static_root.empty()) {
    if (!server.set_mount_point("/", config_.static_root.c_str())) {
      std::cerr << "metricsd: не удалось смонтировать статику: " << config_.static_root
                << std::endl;
    }
  }

  server.set_default_headers({{"X-Frame-Options", "DENY"}});

  std::cout << "metricsd: http://" << config_.bind_host << ":" << config_.port << "/"
            << " (статика: " << config_.static_root << ")" << std::endl;

  const bool ok =
      server.listen(config_.bind_host.c_str(), static_cast<int>(config_.port));
  g_active_server.store(nullptr);

  if (!ok) {
    std::cerr << "metricsd: listen() завершился с ошибкой" << std::endl;
  }
}

void HttpServer::stop() {
  httplib::Server* active = g_active_server.load();
  if (active != nullptr) {
    active->stop();
  }
}

} 
