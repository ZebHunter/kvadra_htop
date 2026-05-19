#pragma once

#include <cstdint>
#include <optional>
#include <string>
#include <string_view>

namespace kvadra::adapters::proc {

struct ParsedProcessStat {
  std::int32_t pid = 0;
  std::string comm;
  char state = '?';
  std::uint64_t utime = 0;
  std::uint64_t stime = 0;
  std::uint64_t rss_pages = 0;
};

std::optional<ParsedProcessStat> parse_process_stat_line(std::string_view line);

} 
