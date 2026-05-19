#include "kvadra/adapters/proc/proc_metrics_source.hpp"

#include "kvadra/adapters/proc/process_stat_parser.hpp"

#include <dirent.h>
#include <unistd.h>

#include <algorithm>
#include <fstream>
#include <sstream>

namespace kvadra::adapters::proc {

namespace {

constexpr const char* kProcRoot = "/proc";
constexpr const char* kProcStat = "/proc/stat";
constexpr const char* kProcLoadAvg = "/proc/loadavg";
constexpr const char* kProcMemInfo = "/proc/meminfo";

bool is_numeric_pid(const char* name) {
  if (name == nullptr || name[0] < '1' || name[0] > '9') {
    return false;
  }
  for (const char* p = name; *p != '\0'; ++p) {
    if (*p < '0' || *p > '9') {
      return false;
    }
  }
  return true;
}

bool read_cpu_sample(application::CpuSample* out) {
  std::ifstream in(kProcStat);
  std::string line;
  if (!std::getline(in, line) || line.rfind("cpu ", 0) != 0) {
    return false;
  }
  std::istringstream iss(line.substr(4));
  std::uint64_t fields[10] = {};
  std::size_t count = 0;
  while (count < 10 && (iss >> fields[count])) {
    ++count;
  }
  if (count < 4) {
    return false;
  }
  const std::uint64_t iowait = count > 4 ? fields[4] : 0;
  out->idle_jiffies = fields[3] + iowait;
  out->total_jiffies = 0;
  for (std::size_t i = 0; i < count; ++i) {
    out->total_jiffies += fields[i];
  }
  return true;
}

bool read_load_average(std::array<double, 3>* out) {
  std::ifstream in(kProcLoadAvg);
  if (!(in >> (*out)[0] >> (*out)[1] >> (*out)[2])) {
    return false;
  }
  return true;
}

bool read_memory_kb(double* total_kb, double* used_kb) {
  std::ifstream in(kProcMemInfo);
  std::string line;
  double mem_total = 0.0;
  double mem_avail = 0.0;
  bool have_total = false;
  bool have_avail = false;

  while (std::getline(in, line)) {
    std::istringstream iss(line);
    std::string key;
    double value = 0.0;
    std::string unit;
    if (!(iss >> key >> value >> unit)) {
      continue;
    }
    if (key == "MemTotal:") {
      mem_total = value;
      have_total = true;
    } else if (key == "MemAvailable:") {
      mem_avail = value;
      have_avail = true;
    }
    if (have_total && have_avail) {
      break;
    }
  }

  if (!have_total) {
    return false;
  }
  *total_kb = mem_total;
  *used_kb = have_avail ? std::max(0.0, mem_total - mem_avail) : mem_total * 0.5;
  return true;
}

bool read_process_rss_kb(const std::int32_t pid, std::uint64_t* rss_kb) {
  std::ifstream in(std::string(kProcRoot) + "/" + std::to_string(pid) + "/status");
  std::string line;
  while (std::getline(in, line)) {
    if (line.rfind("VmRSS:", 0) == 0) {
      std::istringstream iss(line.substr(6));
      std::uint64_t kb = 0;
      std::string unit;
      if (iss >> kb >> unit) {
        *rss_kb = kb;
        return true;
      }
    }
  }
  return false;
}

std::uint64_t rss_kb_from_pages(const std::uint64_t pages) {
  const long page_kb = std::max(1L, ::sysconf(_SC_PAGESIZE) / 1024);
  return pages * static_cast<std::uint64_t>(page_kb);
}

}

std::optional<application::SystemRawSample> ProcMetricsSource::read_sample() {
  application::SystemRawSample sample{};

  if (!read_cpu_sample(&sample.cpu) || !read_load_average(&sample.load_avg) ||
      !read_memory_kb(&sample.mem_total_kb, &sample.mem_used_kb)) {
    return std::nullopt;
  }

  DIR* dir = ::opendir(kProcRoot);
  if (dir == nullptr) {
    return std::nullopt;
  }

  sample.processes.reserve(512);
  dirent* entry = nullptr;
  while ((entry = ::readdir(dir)) != nullptr) {
    if (!is_numeric_pid(entry->d_name)) {
      continue;
    }

    const std::string stat_path =
        std::string(kProcRoot) + "/" + entry->d_name + "/stat";
    std::ifstream stat_file(stat_path);
    std::string line;
    if (!std::getline(stat_file, line)) {
      continue;
    }

    const auto parsed = parse_process_stat_line(line);
    if (!parsed) {
      continue;
    }

    application::ProcessCpuSample row{};
    row.pid = parsed->pid;
    row.name = std::move(parsed->comm);
    row.state = parsed->state;
    row.utime = parsed->utime;
    row.stime = parsed->stime;

    if (!read_process_rss_kb(row.pid, &row.rss_kb)) {
      row.rss_kb = rss_kb_from_pages(parsed->rss_pages);
    }

    sample.processes.push_back(std::move(row));
  }
  ::closedir(dir);

  return sample;
}

} 
