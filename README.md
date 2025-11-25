# Crow API Boilerplate

A production-ready, high-performance REST API boilerplate built with C++ and [Crow](https://crowcpp.org/).

## Features

- **High Performance**: Built on Crow (C++ microframework) and Asio.
- **Authentication**: Stateless JWT (JSON Web Tokens) authentication using `jwt-cpp`.
  - Supports custom claims (roles, permissions, etc.).
  - HS256 signing with secret key validation.
- **Configuration**: Environment-based configuration with `.env` file support.
- **Validation**: JSON schema-like validation helper.
- **Containerization**: Multi-stage `Dockerfile` and `docker-compose` setup.
- **Testing**: Integrated `GoogleTest` suite for unit and integration testing.
- **Build System**: Modern `CMake` setup with `FetchContent` for dependency management.

## Prerequisites

- **C++ Compiler**: C++17 compliant compiler (GCC, Clang, MSVC).
- **CMake**: Version 3.14 or higher.
- **OpenSSL**: Required for JWT signing/verification (`sudo apt install libssl-dev`).
- **Docker** (Optional): For containerized deployment.

## Getting Started

### 1. Clone the Repository

```bash
git clone <repository-url>
cd API_BoilerPlate
```

### 2. Configuration

Copy the sample environment file and configure your settings:

```bash
cp .env .env.local
# Edit .env.local with your preferred settings (PORT, JWT_SECRET, etc.)
```

### 3. Build and Run (Local)

```bash
mkdir build
cd build
cmake ..
make -j$(nproc)
./crow_boilerplate
```

The server will start at `http://0.0.0.0:8080` (or the PORT defined in `.env`).

### 4. Build and Run (Docker)

```bash
docker-compose up --build
```

## API Endpoints

### Public Routes

- `GET /hello`: Returns a simple "Hello, world" text.
- `GET /ping`: Health check, returns `{"pong": true}`.
- `POST /signup`: Register a new user.
  - Body: `{"username": "...", "password": "..."}`
- `POST /login`: Authenticate and receive a JWT.
  - Body: `{"username": "admin", "password": "password123"}` (Default mock credentials)
  - Response: `{"token": "..."}`

### Protected Routes

- `GET /protected`: Example protected resource.
  - Headers: `Authorization: Bearer <your_token>`
  - Response: `{"message": "Hello <user>, you accessed a protected route!"}`

## Testing

The project uses GoogleTest for unit testing.

```bash
cd build
cmake ..
make
ctest --output-on-failure
```

## Project Structure

```
├── include/
│   ├── App.h           # Main Application class and routing logic
│   ├── Config.h        # Environment variable and .env parser
│   ├── jwt_manager.h   # JWT creation and validation logic
│   └── Validator.h     # Input validation helper
├── src/
│   └── main.cpp        # Entry point and route definitions
├── tests/
│   ├── AppTests.cpp    # Tests for App class
│   └── JwtTests.cpp    # Tests for JWT logic
├── Dockerfile          # Multi-stage Docker build
├── docker-compose.yml  # Docker Compose configuration
└── CMakeLists.txt      # Build configuration
```

## Dependencies

- [Crow](https://github.com/CrowCpp/Crow): C++ Microframework for Web.
- [jwt-cpp](https://github.com/Thalhammer/jwt-cpp): JSON Web Token library for C++.
- [GoogleTest](https://github.com/google/googletest): Testing framework.
- [nlohmann/json](https://github.com/nlohmann/json): JSON for Modern C++.

## Configuration Reference

The application is configured via environment variables or a `.env` file in the project root.

| Variable      | Default           | Description                                                           |
| :------------ | :---------------- | :-------------------------------------------------------------------- |
| `PORT`        | `8080`            | Port the server listens on.                                           |
| `LOG_LEVEL`   | `DEBUG`           | Logging level (`DEBUG`, `INFO`, `WARNING`, `ERROR`, `CRITICAL`).      |
| `SERVER_NAME` | `CrowBoilerplate` | Name of the server in response headers.                               |
| `JWT_SECRET`  | `default_...`     | **CRITICAL**: Secret key for signing JWTs. Change this in production! |
| `JWT_ISSUER`  | `crow_app`        | Issuer claim (`iss`) for generated tokens.                            |

## Developer Guide

### Adding a New Route

1.  Open `src/main.cpp`.
2.  Use the `App` instance `s` to register a route.
    ```cpp
    s.get("/my-route", [](const crow::request& req, crow::response& res){
        res.write("My new route!");
        res.end();
    });
    ```

### Protecting a Route with JWT

To protect a route, you need to validate the token manually within the route handler (or create a custom middleware).

```cpp
s.get("/secure-data", [](const crow::request& req, crow::response& res){
    // 1. Extract header
    std::string auth_header = req.get_header_value("Authorization");
    if (auth_header.substr(0, 7) != "Bearer ") {
        res.code = 401;
        res.end();
        return;
    }

    // 2. Validate token
    std::string token = auth_header.substr(7);
    try {
        auto decoded = JwtManager::validate_token(token);
        // Token is valid! Access claims if needed:
        // std::string role = JwtManager::get_claim(decoded, "role");
        res.write("Secure data accessed");
    } catch (...) {
        res.code = 401;
        res.write("Invalid token");
    }
    res.end();
});
```

### Database Integration

This boilerplate uses a mock database. To add a real database (e.g., SQLite, PostgreSQL):

1.  **Choose a Library**:
    - **SQLite**: `sqlite_modern_cpp` (Recommended for simplicity) or `SQLiteCpp`.
    - **PostgreSQL**: `libpqxx`.
    - **ORM**: `sqlpp11` (Advanced).
2.  **Install**: Add the library to `CMakeLists.txt` using `FetchContent` or `find_package`.
3.  **Implement**: Replace the `FAKE_USER` logic in `src/main.cpp` with real DB queries.

## Deployment

### Docker (Recommended)

The provided `Dockerfile` is a multi-stage build that produces a minimal image.

1.  Ensure `JWT_SECRET` is set to a strong random string in `docker-compose.yml` or your deployment environment.
2.  Run `docker-compose up -d --build`.

### Nginx Reverse Proxy

In production, it is recommended to run this API behind Nginx or Apache.

```nginx
server {
    listen 80;
    server_name api.example.com;

    location / {
        proxy_pass http://localhost:8080;
        proxy_set_header Host $host;
        proxy_set_header X-Real-IP $remote_addr;
    }
}
```

## License

MIT
