#pragma once

#include <filesystem>
#include <optional>
#include <string>
#include <vector>

#include "iqv/config.h"

namespace iqv {

struct CheckResult {
    bool valid = true;
    std::vector<std::string> reasons;
};

CheckResult validate_exposure(std::optional<double> exposure_compensation, const AppConfig& config);
CheckResult validate_iso(std::optional<int> iso, const AppConfig& config);
CheckResult validate_shutter_speed(std::optional<double> shutter_speed, const AppConfig& config);
CheckResult validate_white_balance(
    std::optional<int> white_balance_mode,
    std::optional<int> color_temperature,
    const AppConfig& config);
CheckResult validate_brightness(const std::filesystem::path& image_path, const AppConfig& config);
CheckResult validate_sharpness(const std::filesystem::path& image_path, const AppConfig& config);
CheckResult validate_noise_level(const std::filesystem::path& image_path, const AppConfig& config);

}  // namespace iqv
