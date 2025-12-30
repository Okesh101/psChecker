#include "crow_all.h"
#include "checker.h"

using namespace std;

struct CORS {
    struct context{};

    void before_handle(crow::request &req, crow::response &res, context&) {
        // Always set CORS headers
        res.add_header("Access-Control-Allow-Origin", "*");
        res.add_header("Access-Control-Allow-Methods", "GET, POST, PUT, DELETE, PATCH, OPTIONS");
        res.add_header("Access-Control-Allow-Headers", "Content-Type, Authorization, X-Requested-With");
        res.add_header("Access-Control-Max-Age", "86400"); // 24 hours
        
        // For OPTIONS requests, set status and end - but DON'T call res.end()
        if (req.method == crow::HTTPMethod::OPTIONS) {
            res.code = 200; // Use 200 instead of 204 for better compatibility
        }   
    }
    
    void after_handle(crow::request&, crow::response& res, context&) {
        // Ensure CORS headers are always present
        res.add_header("Access-Control-Allow-Origin", "*");
        res.add_header("Access-Control-Allow-Methods", "GET, POST, PUT, DELETE, PATCH, OPTIONS");
        res.add_header("Access-Control-Allow-Headers", "Content-Type, Authorization, X-Requested-With");
    }
};

bool ends_with(const std::string &str, const std::string &suffix) {
    return str.size() >= suffix.size() &&
           str.compare(str.size() - suffix.size(), suffix.size(), suffix) == 0;
}

std::string get_mime_type(const std::string &filename) {
    if (ends_with(filename, ".css")) return "text/css";
    if (ends_with(filename, ".ico")) return "image/x-icon";
    if (ends_with(filename, ".js")) return "application/javascript";
    if (ends_with(filename, ".html")) return "text/html";
    if (ends_with(filename, ".png")) return "image/png";
    if (ends_with(filename, ".jpg") || ends_with(filename, ".jpeg")) return "image/jpeg";
    return "text/plain";
}

int main() {
    crow::App<CORS> app;

    // Serve index.html at root "/"
    CROW_ROUTE(app, "/")([](crow::response &res) {
        res.set_static_file_info("static/index.html");
        res.end();
    });

    CROW_ROUTE(app, "/Check_Password")
    .methods(crow::HTTPMethod::POST, crow::HTTPMethod::OPTIONS, crow::HTTPMethod::GET)
    ([](const crow::request &req, crow::response &res) {

        auto json_body = crow::json::load(req.body);
        if (!json_body || !json_body.has("password")) {
            res.code = 400;
            res.body = R"({"error": "Missing or Invalid Password Field!"})";
            res.end();
            return;
        }
        string password = json_body["password"].s();
        
        // Check password first (compromised or not)
        string feedback = checkPassword(password);

        // Return JSON response
        crow::json::wvalue result;
        result["message"] = feedback;

        res.write(result.dump());
        res.end();
    });
    
    app.bindaddr("0.0.0.0").port(5000).multithreaded().run(); // Listen on all interfaces for docker.io
}