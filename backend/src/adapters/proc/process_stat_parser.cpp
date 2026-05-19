#include "kvadra/adapters/proc/process_stat_parser.hpp"

#include <charconv>
#include <cctype>
#include <fstream>
#include <string>

namespace kvadra::adapters::proc {

namespace {

constexpr std::size_t kStateCharOffset = 2;
constexpr std::size_t kTailOffset = 4;   

constexpr int kFieldsBeforeUtime = 10;

std::string_view trim_ascii(std::string_view text) {
  while (!text.empty() && std::isspace(static_cast<unsigned char>(text.front()))) {
    text.remove_prefix(1);
  }
  while (!text.empty() && std::isspace(static_cast<unsigned char>(text.back()))) {
    text.remove_suffix(1);
  }
  return text;
}

bool next_field(std::string_view* input, std::string_view* field) {
  const auto begin = input->find_first_not_of(' ');
  if (begin == std::string_view::npos) {
    return false;
  }
  const auto end = input->find_first_of(' ', begin);
  if (end == std::string_view::npos) {
    *field = input->substr(begin);
    input->remove_prefix(input->size());
  } else {
    *field = input->substr(begin, end - begin);
    input->remove_prefix(end + 1);
  }
  return true;
}

bool parse_uint64(std::string_view text, std::uint64_t* value) {
  text = trim_ascii(text);
  if (text.empty()) {
    return false;
  }
  const auto [ptr, ec] = std::from_chars(text.data(), text.data() + text.size(), *value);
  return ec == std::errc{} && ptr == text.data() + text.size();
}

bool read_utime_stime(std::string_view tail, std::uint64_t* utime, std::uint64_t* stime) {
  std::string_view rest = tail;
  std::string_view field;
  for (int skipped = 0; skipped < kFieldsBeforeUtime; ++skipped) {
    if (!next_field(&rest, &field)) {
      return false;
    }
  }
  if (!next_field(&rest, &field) || !parse_uint64(field, utime)) {
    return false;
  }
  if (!next_field(&rest, &field) || !parse_uint64(field, stime)) {
    return false;
  }
  return true;
}

void read_resident_pages(std::int32_t pid, std::uint64_t* rss_pages) {
  const std::string statm_path = "/proc/" + std::to_string(pid) + "/statm";
  std::ifstream statm(statm_path);
  std::uint64_t size_pages = 0;
  std::uint64_t resident_pages = 0;
  if (statm >> size_pages >> resident_pages) {
    *rss_pages = resident_pages;
  }
}

} 

std::optional<ParsedProcessStat> parse_process_stat_line(const std::string_view line) {
  const auto open = line.find('(');
  const auto close = line.rfind(')');
  if (open == std::string_view::npos || close == std::string_view::npos || close <= open) {
    return std::nullopt;
  }

  const auto pid_view = trim_ascii(line.substr(0, open));
  std::int32_t pid = 0;
  const auto [pid_end, pid_ec] =
      std::from_chars(pid_view.data(), pid_view.data() + pid_view.size(), pid);
  if (pid_ec != std::errc{} || pid_end != pid_view.data() + pid_view.size()) {
    return std::nullopt;
  }

  if (close + kStateCharOffset >= line.size()) {
    return std::nullopt;
  }

  const auto tail = line.substr(close + kTailOffset);
  if (tail.empty()) {
    return std::nullopt;
  }

  ParsedProcessStat out{};
  out.pid = pid;
  out.comm.assign(line.data() + static_cast<std::ptrdiff_t>(open + 1),
                  static_cast<std::size_t>(close - open - 1));
  out.state = line[close + kStateCharOffset];

  if (!read_utime_stime(tail, &out.utime, &out.stime)) {
    return std::nullopt;
  }

  read_resident_pages(out.pid, &out.rss_pages);

  return out;
}

} 
