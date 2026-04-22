#include "iqv/scorer.h"

#include <algorithm>

namespace iqv {

int calculate_score(
    const std::unordered_map<std::string, bool>& check_results,
    const AppConfig& config) {
    int total_weight = 0;
    for (const auto& item : config.scoring.weights) {
        total_weight += item.second;
    }

    if (total_weight <= 0) {
        return 100;
    }

    int deduction = 0;
    for (const auto& item : check_results) {
        const auto weight_it = config.scoring.weights.find(item.first);
        const int weight = (weight_it == config.scoring.weights.end()) ? 0 : weight_it->second;

        if (!item.second) {
            deduction += weight;
        }
    }

    const int score = static_cast<int>(
        (((static_cast<double>(total_weight - deduction) / static_cast<double>(total_weight)) * 100.0) + 0.5));

    return std::clamp(score, 0, 100);
}

}  // namespace iqv
