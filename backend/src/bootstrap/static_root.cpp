#include "kvadra/bootstrap/static_root.hpp"

#include <cstdlib>
#include <filesystem>
#include <vector>

namespace fs = std::filesystem;

namespace kvadra::bootstrap {
namespace {

constexpr const char* kEnvStaticRoot = "KVADRA_STATIC_ROOT";

bool has_index_html(const fs::path& dir) {
  std::error_code ec;
  return fs::is_regular_file(dir / "index.html", ec);
}

std::string try_candidate(fs::path candidate) {
  std::error_code ec;
  candidate = fs::weakly_canonical(candidate, ec);
  if (ec) {
    return {};
  }
  if (has_index_html(candidate)) {
    return candidate.string();
  }
  return {};
}

std::string from_executable(const char* argv0) {
  if (argv0 == nullptr || argv0[0] == '\0') {
    return {};
  }
  std::error_code ec;
  const fs::path exe_dir = fs::absolute(fs::path(argv0), ec).parent_path();
  if (ec) {
    return {};
  }

  const std::vector<fs::path> candidates = {
      exe_dir / ".." / ".." / "frontend" / "dist",
      exe_dir / ".." / "frontend" / "dist",
      exe_dir / "frontend" / "dist",
  };

  for (const auto& relative : candidates) {
    if (const std::string resolved = try_candidate(exe_dir / relative); !resolved.empty()) {
      return resolved;
    }
  }
  return {};
}

} 

std::string resolve_static_root(const char* argv0, const int argc, char** argv) {
  if (const char* env = std::getenv(kEnvStaticRoot); env != nullptr && env[0] != '\0') {
    return env;
  }

  if (argc >= 3 && argv[2] != nullptr && argv[2][0] != '\0') {
    return argv[2];
  }

  if (const std::string from_exe = from_executable(argv0); !from_exe.empty()) {
    return from_exe;
  }

  if (const std::string cwd = try_candidate(fs::current_path() / "frontend" / "dist");
      !cwd.empty()) {
    return cwd;
  }

  return (fs::current_path() / "frontend" / "dist").string();
}

} 
