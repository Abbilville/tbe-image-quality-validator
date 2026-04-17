#include "iqv/file_handler.h"

#include <stdexcept>
#include <string>

namespace iqv {
namespace fs = std::filesystem;
namespace {

fs::path build_unique_destination(const fs::path& destination_dir, const fs::path& file_name) {
    fs::path candidate = destination_dir / file_name;
    if (!fs::exists(candidate)) {
        return candidate;
    }

    const std::string stem = file_name.stem().string();
    const std::string ext = file_name.extension().string();

    int counter = 1;
    while (true) {
        candidate = destination_dir / fs::path(stem + "_" + std::to_string(counter) + ext);
        if (!fs::exists(candidate)) {
            return candidate;
        }
        ++counter;
    }
}

}  // namespace

fs::path copy_image_safely(const fs::path& source_path, const fs::path& destination_dir) {
    if (!fs::exists(source_path) || !fs::is_regular_file(source_path)) {
        throw std::runtime_error("Source image not found: " + source_path.string());
    }

    fs::create_directories(destination_dir);

    const fs::path file_name = source_path.filename();
    const fs::path destination_path = build_unique_destination(destination_dir, file_name);

    fs::copy_file(source_path, destination_path, fs::copy_options::none);
    return destination_path;
}

}  // namespace iqv
