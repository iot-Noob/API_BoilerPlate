#include <jwt-cpp/jwt.h>
#include <string>
#include <chrono>
#include <iostream>
#include <unordered_map>
#include "Config.h"

class JwtManager {
public:
    // Create a token for a given user_id with optional custom claims
    static std::string create_token(const std::string& user_id, const std::unordered_map<std::string, std::string>& claims = {}) {
        auto secret = get_secret();
        auto now = std::chrono::system_clock::now();
        auto expires = now + std::chrono::hours(24);

        auto builder = jwt::create()
            .set_issuer(Config::get_env("JWT_ISSUER", "crow_app"))
            .set_type("JWS")
            .set_issued_at(now)
            .set_expires_at(expires)
            .set_subject(user_id);

        // Add custom claims
        for (const auto& [key, value] : claims) {
            builder.set_payload_claim(key, jwt::claim(value));
        }

        return builder.sign(jwt::algorithm::hs256{secret});
    }

    // Validate a token and return the decoded JWT object
    // Throws exception if invalid
    static jwt::decoded_jwt<jwt::traits::kazuho_picojson> validate_token(const std::string& token) {
        auto secret = get_secret();
        auto verifier = jwt::verify()
            .allow_algorithm(jwt::algorithm::hs256{secret})
            .with_issuer(Config::get_env("JWT_ISSUER", "crow_app"));

        auto decoded = jwt::decode(token);
        verifier.verify(decoded);
        return decoded;
    }

    // Helper to get user_id from decoded token
    static std::string get_user_id(const jwt::decoded_jwt<jwt::traits::kazuho_picojson>& decoded) {
        return decoded.get_subject();
    }

    // Helper to get a custom claim (returns empty string if missing or not a string)
    static std::string get_claim(const jwt::decoded_jwt<jwt::traits::kazuho_picojson>& decoded, const std::string& key) {
        if (decoded.has_payload_claim(key)) {
            auto claim = decoded.get_payload_claim(key);
            if (claim.get_type() == jwt::json::type::string) {
                return claim.as_string();
            }
            // You can add handling for other types here if needed
        }
        return "";
    }

private:
    static std::string get_secret() {
        return Config::get_env("JWT_SECRET", "default_secret_do_not_use_in_prod");
    }
};