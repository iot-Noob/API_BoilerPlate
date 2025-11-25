#pragma once
#include <crow.h>
#include <memory>
#include <crow/middlewares/cors.h>
#include <mutex>
#include <vector>
#include <string>
#include <functional>
#include <utility>
#include "Config.h"

// Portable "allow all" CORS middleware: avoids depending on fork-specific CORS API.
struct AllowAllCorsMiddleware {
    struct context {};

    void before_handle(crow::request& req, crow::response& res, context&)
    {
        res.set_header("Access-Control-Allow-Origin", "*");
        res.set_header("Access-Control-Allow-Methods", "GET, POST, PUT, DELETE, OPTIONS, PATCH, HEAD");
        res.set_header("Access-Control-Allow-Headers", "Content-Type, Authorization, Accept, Origin, X-Requested-With");
        res.set_header("Access-Control-Allow-Credentials", "true");

        if (req.method == crow::HTTPMethod::Options) {
            res.code = 204;
            res.end();
        }
    }

    void after_handle(crow::request&, crow::response&, context&)
    {
    }
};

// Apply our middleware first, then the built-in CORSHandler (if present).
using CrowApp = crow::App<AllowAllCorsMiddleware, crow::CORSHandler>;

class App
{
protected:
    std::unique_ptr<CrowApp> app;
    mutable std::mutex endpoints_mtx;

    struct Endpoint
    {
        std::string path;
        std::string method;
        std::string description;
        // callable that, when invoked with a CrowApp&, will attach the route
        std::function<void(CrowApp &)> attach;
    };

    // keep insertion order and rich metadata
    std::vector<Endpoint> endpoints;

public:
    App();
    virtual ~App();

    CrowApp &get_app();

    virtual void register_routes();

    template <typename Handler>
    void register_get(const std::string &path, Handler &&handler, const std::string &description = {})
    {
        // create an attach lambda that captures the handler by value
        auto attach = [p = path, h = std::forward<Handler>(handler)](CrowApp &a) mutable
        {
            a.route_dynamic(p).methods("GET"_method)(h);
        };

        {
            std::lock_guard<std::mutex> lk(endpoints_mtx);
            endpoints.push_back(Endpoint{path, "GET", description, std::move(attach)});
        }

        // attach immediately for backward compatibility
        endpoints.back().attach(*app);
    }

    template <typename Handler>
    void register_post(const std::string &path, Handler &&handler, const std::string &description = {})
    {
        auto attach = [p = path, h = std::forward<Handler>(handler)](CrowApp &a) mutable
        {
            a.route_dynamic(p).methods("POST"_method)(h);
        };

        {
            std::lock_guard<std::mutex> lk(endpoints_mtx);
            endpoints.push_back(Endpoint{path, "POST", description, std::move(attach)});
        }

        endpoints.back().attach(*app);
    }

    template <typename Handler>
    void register_put(const std::string &path, Handler &&handler, const std::string &description = {})
    {
        auto attach = [p = path, h = std::forward<Handler>(handler)](CrowApp &a) mutable
        {
            a.route_dynamic(p).methods("PUT"_method)(h);
        };

        {
            std::lock_guard<std::mutex> lk(endpoints_mtx);
            endpoints.push_back(Endpoint{path, "PUT", description, std::move(attach)});
        }

        endpoints.back().attach(*app);
    }

    template <typename Handler>
    void register_delete(const std::string &path, Handler &&handler, const std::string &description = {})
    {
        auto attach = [p = path, h = std::forward<Handler>(handler)](CrowApp &a) mutable
        {
            a.route_dynamic(p).methods("DELETE"_method)(h);
        };

        {
            std::lock_guard<std::mutex> lk(endpoints_mtx);
            endpoints.push_back(Endpoint{path, "DELETE", description, std::move(attach)});
        }

        endpoints.back().attach(*app);
    }

    // FastAPI-style convenience aliases
    template <typename Handler>
    void get(const std::string &path, Handler &&handler, const std::string &description = {})
    {
        register_get(path, std::forward<Handler>(handler), description);
    }

    template <typename Handler>
    void post(const std::string &path, Handler &&handler, const std::string &description = {})
    {
        register_post(path, std::forward<Handler>(handler), description);
    }

    template <typename Handler>
    void put(const std::string &path, Handler &&handler, const std::string &description = {})
    {
        register_put(path, std::forward<Handler>(handler), description);
    }

    template <typename Handler>
    void del(const std::string &path, Handler &&handler, const std::string &description = {})
    {
        register_delete(path, std::forward<Handler>(handler), description);
    }

    // You can add register_patch/head/options similarly if needed.

    // return a list of endpoint paths (keeps backward-compatible API)
    std::vector<std::string> get_endpoints() const
    {
        std::lock_guard<std::mutex> lk(endpoints_mtx);
        std::vector<std::string> out;
        out.reserve(endpoints.size());
        for (auto &e : endpoints)
            out.push_back(e.path);
        return out;
    }

    // call to (re-)attach all stored endpoints to the app (useful if app recreated)
    void register_all_endpoints()
    {
        std::lock_guard<std::mutex> lk(endpoints_mtx);
        for (auto &e : endpoints){
            e.attach(*app); 
        }
        
    }

#include "Config.h"

    void start_app(){
        std::string host = Config::get_env("HOST", "0.0.0.0");
        int port = Config::get_int_env("PORT", 8080);
        std::string server_name = Config::get_env("SERVER_NAME", "CrowApp");
        std::string log_level = Config::get_env("LOG_LEVEL", "DEBUG");
        
        crow::LogLevel crow_log_level = crow::LogLevel::Debug;
        if (log_level == "INFO") crow_log_level = crow::LogLevel::Info;
        else if (log_level == "WARNING") crow_log_level = crow::LogLevel::Warning;
        else if (log_level == "ERROR") crow_log_level = crow::LogLevel::Error;
        else if (log_level == "CRITICAL") crow_log_level = crow::LogLevel::Critical;

        std::cout << "Starting server on " << host << ":" << port << " with log level " << log_level << "\n";

        app->bindaddr(host)
        .port(port)
        .multithreaded()
        .server_name(server_name)
        .loglevel(crow_log_level)
        .run();
    }

};