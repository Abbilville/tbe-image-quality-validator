#pragma once

#include <string>
#include <unordered_map>

#include "iqv/config.h"

namespace iqv {

int calculate_score(
    const std::unordered_map<std::string, bool>& check_results,
    const AppConfig& config);

}  // namespace iqv
