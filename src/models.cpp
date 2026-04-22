#include "iqv/models.h"

#include <sstream>

namespace iqv {
namespace {

std::string escape_json(const std::string& value) {
    std::string escaped;
    escaped.reserve(value.size() + 8);

    for (const char ch : value) {
        switch (ch) {
            case '"':
                escaped += "\\\"";
                break;
            case '\\':
                escaped += "\\\\";
                break;
            case '\b':
                escaped += "\\b";
                break;
            case '\f':
                escaped += "\\f";
                break;
            case '\n':
                escaped += "\\n";
                break;
            case '\r':
                escaped += "\\r";
                break;
            case '\t':
                escaped += "\\t";
                break;
            default:
                escaped += ch;
                break;
        }
    }

    return escaped;
}

}  // namespace

std::string ValidationResult::to_json() const {
    std::ostringstream oss;
    oss << "{\n";
    oss << "  \"status\": \"" << escape_json(status) << "\",\n";
    oss << "  \"file_name\": \"" << escape_json(file_name) << "\",\n";
    oss << "  \"output_path\": ";

    if (output_path.has_value()) {
        oss << "\"" << escape_json(output_path.value()) << "\"";
    } else {
        oss << "null";
    }

    oss << ",\n";
    oss << "  \"score\": " << score << ",\n";
    oss << "  \"reasons\": [";

    if (!reasons.empty()) {
        oss << "\n";
        for (std::size_t i = 0; i < reasons.size(); ++i) {
            oss << "    \"" << escape_json(reasons[i]) << "\"";
            if (i + 1 < reasons.size()) {
                oss << ",";
            }
            oss << "\n";
        }
        oss << "  ";
    }

    oss << "]\n";
    oss << "}";
    return oss.str();
}

}  // namespace iqv
