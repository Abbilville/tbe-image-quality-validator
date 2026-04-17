#pragma once

#include <optional>
#include <string>
#include <unordered_map>
#include <vector>

namespace iqv {

struct BatchMetadata {
    std::string file_name;
    std::optional<double> exposure_compensation;
    std::optional<int> iso;
    std::optional<double> mean_brightness;
};

std::unordered_map<std::string, std::vector<std::string>> check_consistency(
    const std::vector<BatchMetadata>& batch_metadata);

}  // namespace iqv
