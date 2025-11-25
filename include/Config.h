#pragma once
#include <string>
#include <cstdlib>
#include <iostream>

#include <fstream>
#include <sstream>
#include <algorithm>

class Config {
private:
    static std::string trim(const std::string& str) {
        size_t first = str.find_first_not_of(" \t");
        if (std::string::npos == first) {
            return str;
        }
        size_t last = str.find_last_not_of(" \t");
        return str.substr(first, (last - first + 1));
    }

public:
    static void load_env_file(const std::string& path) {
        std::ifstream file(path);
        if (!file.is_open()) {
            // It's okay if .env doesn't exist, we'll just use defaults/env vars
            return;
        }
        
        std::string line;
        while (std::getline(file, line)) {
            std::string trimmed = trim(line);
            if (trimmed.empty() || trimmed[0] == '#') continue;

            size_t delimiterPos = trimmed.find('=');
            if (delimiterPos != std::string::npos) {
                std::string key = trim(trimmed.substr(0, delimiterPos));
                std::string value = trim(trimmed.substr(delimiterPos + 1));
                
                // Only set if not already set (env vars take precedence over .env file usually, 
                // but here we are simulating "loading" them. 
                // setenv's 3rd arg: 1 = overwrite, 0 = don't overwrite.
                // Usually .env is a fallback or a convenient way to set them.
                // Let's overwrite to ensure the file controls local dev.
                setenv(key.c_str(), value.c_str(), 1);
            }
        }
        std::cout << "Loaded configuration from " << path << "\n";
    }

    static std::string get_env(const std::string& key, const std::string& default_value = "") {
        const char* val = std::getenv(key.c_str());
        return val ? std::string(val) : default_value;
    }

    static int get_int_env(const std::string& key, int default_value = 0) {
        const char* val = std::getenv(key.c_str());
        if (!val) return default_value;
        try {
            return std::stoi(val);
        } catch (...) {
            std::cerr << "Warning: Invalid integer for env var " << key << ", using default.\n";
            return default_value;
        }
    }
};
