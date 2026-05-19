#pragma once

#include <cstddef>
#include <cstdint>
#include <string>

namespace kvadra {

struct MonitorConfig {
  std::size_t top_process_count = 32;
  std::size_t process_scan_reserve = 512;
};

struct HttpConfig {
  std::uint16_t port = 8765;
  std::string bind_host = "127.0.0.1";
  std::string static_root;
};

}
