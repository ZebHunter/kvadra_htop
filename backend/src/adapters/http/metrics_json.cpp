#include "kvadra/adapters/http/metrics_json.hpp"

#include <nlohmann/json.hpp>

namespace kvadra::adapters::http {

std::string serialize_metrics_json(const domain::SystemSnapshot& snapshot) {
  nlohmann::json root;
  root["load"] = {snapshot.load_avg[0], snapshot.load_avg[1], snapshot.load_avg[2]};
  root["mem_total_kb"] = snapshot.mem_total_kb;
  root["mem_used_kb"] = snapshot.mem_used_kb;
  root["cpu_total_percent"] = snapshot.cpu_total_percent;
  root["processes"] = nlohmann::json::array();

  for (const auto& process : snapshot.processes) {
    nlohmann::json item;
    item["pid"] = process.pid;
    item["name"] = process.name;
    item["state"] = std::string(1, process.state);
    item["cpu_percent"] = process.cpu_percent;
    item["rss_kb"] = process.rss_kb;
    root["processes"].push_back(std::move(item));
  }

  return root.dump();
}

} 
