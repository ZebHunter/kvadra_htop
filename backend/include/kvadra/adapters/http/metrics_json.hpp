#pragma once

#include "kvadra/domain/model.hpp"

#include <string>

namespace kvadra::adapters::http {

std::string serialize_metrics_json(const domain::SystemSnapshot& snapshot);

} 
