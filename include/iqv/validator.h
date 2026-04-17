#pragma once

#include <filesystem>

#include "iqv/config.h"
#include "iqv/models.h"

namespace iqv {

ValidationResult validate_image(
    const std::filesystem::path& image_path,
    const AppConfig& config,
    const std::filesystem::path& project_root);

}  // namespace iqv
