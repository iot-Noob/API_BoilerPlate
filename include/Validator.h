#pragma once
#include <crow.h>
#include <string>
#include <vector>

class Validator {
public:
    // Returns empty string if valid, error message otherwise
    static std::string validate_json(const crow::json::rvalue& json, const std::vector<std::string>& required_fields) {
        if (!json) return "Invalid JSON body";
        for (const auto& field : required_fields) {
            if (!json.has(field)) {
                return "Missing required field: " + field;
            }
        }
        return "";
    }
};
