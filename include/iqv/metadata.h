#pragma once

#include <filesystem>
#include <optional>

namespace iqv {

struct ImageMetadata {
    std::optional<int> iso;
    std::optional<double> shutter_speed;
    std::optional<double> exposure_compensation;
    std::optional<int> white_balance_mode;
    std::optional<int> color_temperature;
};

ImageMetadata get_image_metadata(const std::filesystem::path& image_path);

}  // namespace iqv
