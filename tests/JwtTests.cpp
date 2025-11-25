#include <gtest/gtest.h>
#include "../include/jwt_manager.h"
#include <thread>

TEST(JwtManagerTest, CreateAndValidateToken) {
    std::string user_id = "user_123";
    std::string token = JwtManager::create_token(user_id);
    
    EXPECT_FALSE(token.empty());
    
    try {
        auto decoded = JwtManager::validate_token(token);
        EXPECT_EQ(JwtManager::get_user_id(decoded), user_id);
    } catch (...) {
        FAIL() << "Token validation failed";
    }
}

TEST(JwtManagerTest, CreateTokenWithClaims) {
    std::string user_id = "user_456";
    std::unordered_map<std::string, std::string> claims;
    claims["role"] = "admin";
    claims["email"] = "admin@example.com";

    std::string token = JwtManager::create_token(user_id, claims);
    
    try {
        auto decoded = JwtManager::validate_token(token);
        EXPECT_EQ(JwtManager::get_user_id(decoded), user_id);
        EXPECT_EQ(JwtManager::get_claim(decoded, "role"), "admin");
        EXPECT_EQ(JwtManager::get_claim(decoded, "email"), "admin@example.com");
        EXPECT_EQ(JwtManager::get_claim(decoded, "missing"), "");
    } catch (...) {
        FAIL() << "Token validation failed";
    }
}

TEST(JwtManagerTest, InvalidToken) {
    std::string token = "invalid.token.string";
    EXPECT_THROW(JwtManager::validate_token(token), std::exception);
}
