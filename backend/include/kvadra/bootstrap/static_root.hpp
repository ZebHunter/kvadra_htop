#pragma once

#include <string>

namespace kvadra::bootstrap {

std::string resolve_static_root(const char* argv0, int argc, char** argv);

}
