#include "../include/App.h"
#include "../include/jwt_manager.h"
#include "../include/Validator.h"
#include <iostream>
#include <string>
#include <vector>

int main()
{
    // Load environment variables from .env file
    Config::load_env_file(".env");

	App s;

	// Simple hello route
	s.get("/hello", [](const crow::request&, crow::response& res){
		res.set_header("Content-Type", "text/plain");
		res.write("Hello, world\n");
		res.end();
	}, "Returns Hello world");

	// Ping route returning JSON
	s.get("/ping", [](const crow::request&, crow::response& res){
		res.set_header("Content-Type", "application/json");
		res.write("{\"pong\":true}\n");
		res.end();
	}, "Health check");

	// Fake user database
	const std::string FAKE_USER = "admin";
	const std::string FAKE_PASS = "password123";

	// Signup route (Mock)
	s.post("/signup", [](const crow::request& req, crow::response& res){
		auto json = crow::json::load(req.body);
		std::string error = Validator::validate_json(json, {"username", "password"});
		if (!error.empty()) {
			res.code = 400;
			res.write(error);
			res.end();
			return;
		}

		// Mock saving user...
		res.code = 201;
		res.write("{\"message\": \"User created successfully\"}");
		res.end();
	}, "Create a new user");

	// Login route
	s.post("/login", [FAKE_USER, FAKE_PASS](const crow::request& req, crow::response& res){
		auto json = crow::json::load(req.body);
		std::string error = Validator::validate_json(json, {"username", "password"});
		if (!error.empty()) {
			res.code = 400;
			res.write(error);
			res.end();
			return;
		}

		std::string username = json["username"].s();
		std::string password = json["password"].s();

		if (username == FAKE_USER && password == FAKE_PASS) {
			// Create claims
			std::unordered_map<std::string, std::string> claims;
			claims["role"] = "admin";
			
			std::string token = JwtManager::create_token(username, claims);
			res.write("{\"token\": \"" + token + "\"}");
		} else {
			res.code = 401;
			res.write("{\"error\": \"Invalid credentials\"}");
		}
		res.end();
	}, "Login and get JWT");

	// Protected route
	s.get("/protected", [](const crow::request& req, crow::response& res){
		std::string auth_header = req.get_header_value("Authorization");
		if (auth_header.substr(0, 7) != "Bearer ") {
			res.code = 401;
			res.write("{\"error\": \"Missing or invalid Authorization header\"}");
			res.end();
			return;
		}

		std::string token = auth_header.substr(7);
		try {
			auto decoded = JwtManager::validate_token(token);
			std::string user_id = JwtManager::get_user_id(decoded);
			res.write("{\"message\": \"Hello " + user_id + ", you accessed a protected route!\"}");
		} catch (...) {
			res.code = 401;
			res.write("{\"error\": \"Invalid or expired token\"}");
		}
		res.end();
	}, "Protected endpoint requiring JWT");

	// List registered routes (keeps compatibility with get_endpoints())
	s.get("/routes", [&s](const crow::request&, crow::response& res){
		auto eps = s.get_endpoints();
		std::string out = "[";
		for (size_t i = 0; i < eps.size(); ++i) {
			out += '"' + eps[i] + '"';
			if (i + 1 < eps.size()) out += ',';
		}
		out += "]\n";
		res.set_header("Content-Type", "application/json");
		res.write(out);
		res.end();

	}, "List endpoints");

	// Start server (blocking). Use multithreaded=true to allow concurrent handling if supported.
    s.start_app();

	return 0;
}