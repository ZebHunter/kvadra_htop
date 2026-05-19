#include "kvadra/application/metrics_collector.hpp"

#include "kvadra/application/cpu_usage.hpp"
#include "kvadra/application/process_ranker.hpp"

#include <unistd.h>

#include <unordered_map>

namespace kvadra::application {

MetricsCollector::MetricsCollector(ports::IMetricsSource& source, MonitorConfig config)
    : source_(source), config_(std::move(config)) {}

domain::SystemSnapshot MetricsCollector::sample() {
  domain::SystemSnapshot result{};

  const auto current = source_.read_sample();
  if (!current) {
    return result;
  }

  result.load_avg = current->load_avg;
  result.mem_total_kb = current->mem_total_kb;
  result.mem_used_kb = current->mem_used_kb;

  if (!has_baseline_) {
    baseline_ = *current;
    has_baseline_ = true;
    return result;
  }

  const CpuUsageDelta cpu = compute_cpu_usage(current->cpu, baseline_.cpu);
  result.cpu_total_percent = cpu.total_percent;

  const long processor_count = std::max(1L, ::sysconf(_SC_NPROCESSORS_ONLN));

  std::unordered_map<std::int32_t, const ProcessCpuSample*> prev_by_pid;
  prev_by_pid.reserve(baseline_.processes.size());
  for (const auto& p : baseline_.processes) {
    prev_by_pid.emplace(p.pid, &p);
  }

  std::vector<RankedProcess> ranked;
  ranked.reserve(current->processes.size());

  for (const auto& cur : current->processes) {
    const auto it = prev_by_pid.find(cur.pid);
    if (it == prev_by_pid.end()) {
      continue;
    }
    const ProcessCpuSample& prev = *it->second;
    const std::uint64_t cur_ticks = cur.utime + cur.stime;
    const std::uint64_t prev_ticks = prev.utime + prev.stime;
    if (cur_ticks < prev_ticks) {
      continue;
    }
    const std::uint64_t ticks_delta = cur_ticks - prev_ticks;

    domain::ProcessRow row{};
    row.pid = cur.pid;
    row.name = cur.name;
    row.state = cur.state;
    row.rss_kb = cur.rss_kb;
    row.cpu_percent =
        compute_process_cpu_percent(ticks_delta, cpu.total_delta, processor_count);

    ranked.push_back(RankedProcess{std::move(row), ticks_delta});
  }

  result.processes = select_top_by_cpu(std::move(ranked), config_.top_process_count);

  baseline_ = *current;
  return result;
}

}
