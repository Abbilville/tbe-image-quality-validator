#include "iqv/config.h"

#include <stdexcept>

#include <yaml-cpp/yaml.h>

namespace iqv {
namespace {

template <typename T>
T node_or(const YAML::Node& node, const char* key, const T& fallback) {
    const YAML::Node child = node[key];
    if (!child) {
        return fallback;
    }
    return child.as<T>();
}

}  // namespace

AppConfig load_config(const std::filesystem::path& config_path) {
    YAML::Node root;
    try {
        root = YAML::LoadFile(config_path.string());
    } catch (const std::exception& ex) {
        throw std::runtime_error("Failed to load config file: " + config_path.string() + ". " + ex.what());
    }

    AppConfig config;

    if (const YAML::Node exposure = root["exposure"]) {
        config.exposure.min = node_or<double>(exposure, "min", config.exposure.min);
        config.exposure.max = node_or<double>(exposure, "max", config.exposure.max);
    }

    if (const YAML::Node iso = root["iso"]) {
        config.iso.ideal_max = node_or<int>(iso, "ideal_max", config.iso.ideal_max);
        config.iso.absolute_max = node_or<int>(iso, "absolute_max", config.iso.absolute_max);
    }

    if (const YAML::Node shutter_speed = root["shutter_speed"]) {
        config.shutter_speed.min_fraction =
            node_or<int>(shutter_speed, "min_fraction", config.shutter_speed.min_fraction);
        config.shutter_speed.ideal_fraction =
            node_or<int>(shutter_speed, "ideal_fraction", config.shutter_speed.ideal_fraction);
    }

    if (const YAML::Node white_balance = root["white_balance"]) {
        config.white_balance.min_kelvin =
            node_or<int>(white_balance, "min_kelvin", config.white_balance.min_kelvin);
        config.white_balance.max_kelvin =
            node_or<int>(white_balance, "max_kelvin", config.white_balance.max_kelvin);
    }

    if (const YAML::Node brightness = root["brightness"]) {
        config.brightness.min_mean = node_or<double>(brightness, "min_mean", config.brightness.min_mean);
        config.brightness.max_mean = node_or<double>(brightness, "max_mean", config.brightness.max_mean);
        config.brightness.histogram_dark_threshold =
            node_or<int>(brightness, "histogram_dark_threshold", config.brightness.histogram_dark_threshold);
        config.brightness.histogram_bright_threshold =
            node_or<int>(brightness, "histogram_bright_threshold", config.brightness.histogram_bright_threshold);
        config.brightness.max_dark_ratio =
            node_or<double>(brightness, "max_dark_ratio", config.brightness.max_dark_ratio);
        config.brightness.max_bright_ratio =
            node_or<double>(brightness, "max_bright_ratio", config.brightness.max_bright_ratio);
    }

    if (const YAML::Node sharpness = root["sharpness"]) {
        config.sharpness.min_laplacian =
            node_or<double>(sharpness, "min_laplacian", config.sharpness.min_laplacian);
    }

    if (const YAML::Node noise = root["noise"]) {
        config.noise.max_std = node_or<double>(noise, "max_std", config.noise.max_std);
    }

    config.scoring.weights = {
        {"exposure", 15},
        {"iso", 10},
        {"shutter_speed", 20},
        {"white_balance", 10},
        {"brightness", 15},
        {"sharpness", 20},
        {"noise", 10},
    };

    if (const YAML::Node scoring = root["scoring"]) {
        if (const YAML::Node weights = scoring["weights"]) {
            for (auto it = weights.begin(); it != weights.end(); ++it) {
                config.scoring.weights[it->first.as<std::string>()] = it->second.as<int>();
            }
        }
    }

    return config;
}

}  // namespace iqv
