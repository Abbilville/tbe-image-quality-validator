#pragma once

#include <optional>
#include <string>
#include <vector>

namespace iqv {

struct ValidationResult {
    std::string file_name;
    std::optional<std::string> output_path;
    std::string status = "VALID";
    int score = 100;
    std::vector<std::string> reasons;

    std::string to_json() const;
};

}  // namespace iqv
