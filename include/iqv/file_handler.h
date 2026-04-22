#pragma once

#include <filesystem>

namespace iqv {

std::filesystem::path copy_image_safely(
    const std::filesystem::path& source_path,
    const std::filesystem::path& destination_dir);

}  // namespace iqv
