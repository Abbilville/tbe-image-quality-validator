#include <filesystem>
#include <iostream>
#include <string>

#include "iqv/config.h"
#include "iqv/models.h"
#include "iqv/validator.h"

namespace fs = std::filesystem;

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Usage: image-quality-validator <image_path> [--config <config_path>]\n";
        return 2;
    }

    fs::path image_path = argv[1];
    fs::path config_path = "config.yaml";

    for (int i = 2; i < argc; ++i) {
        const std::string arg = argv[i];
        if (arg == "--config") {
            if (i + 1 >= argc) {
                std::cerr << "Missing value for --config\n";
                return 2;
            }
            config_path = argv[++i];
            continue;
        }

        std::cerr << "Unknown argument: " << arg << "\n";
        return 2;
    }

    iqv::AppConfig config;
    try {
        config = iqv::load_config(config_path);
    } catch (const std::exception& ex) {
        iqv::ValidationResult error_result{
            image_path.filename().string(),
            std::nullopt,
            "INVALID",
            0,
            {std::string("Config error: ") + ex.what()},
        };
        std::cout << error_result.to_json() << "\n";
        return 1;
    }

    const fs::path project_root = fs::absolute(config_path).parent_path();
    const iqv::ValidationResult result = iqv::validate_image(image_path, config, project_root);

    std::cout << result.to_json() << "\n";
    return (result.status == "VALID") ? 0 : 1;
}
