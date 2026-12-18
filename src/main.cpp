/* ============================================================================
   NOVACPP BACKEND SERVER ENTRYPOINT
   Main orchestration file: environment loader, database pool, and routing.

   ============================================================================
   MINIMAL MAIN BOILERPLATE (To start fresh, you can use this minimal template):
   ============================================================================
   #include "../novacpp/html.hpp"
   #include "../novacpp/env.hpp"
   #include "../novacpp/state.hpp"
   #include "../novacpp/worker_pool.hpp"
   #include "../novacpp/redis_state.hpp"
   #include "backend/Database.hpp"
   #include "backend/Auth.hpp"

   void renderHomePage(np::RenderContext& np);

   int main() {
       np::loadEnv(".env");
       Database::connect();
       np::NovaBuilder np;
       np.route("/", renderHomePage);
       np.listen(8080);
       return 0;
   }
   ============================================================================ */

#include "../novacpp/html.hpp"
#include "../novacpp/env.hpp"
#include "../novacpp/state.hpp"
#include "../novacpp/worker_pool.hpp"
#include "../novacpp/redis_state.hpp"
#include "backend/Database.hpp"
#include "backend/Auth.hpp"
#include "components/DocsComponents.hpp"
#include "docs/DocsData.hpp"
#include <csignal>
#include <cstdlib>

namespace {
std::string escapeJsonStr(const std::string& s) {
    std::string out;
    out.reserve(s.size() + 8);
    for (unsigned char c : s) {
        switch (c) {
            case '"': out += "\\\""; break;
            case '\\': out += "\\\\"; break;
            case '\b': out += "\\b"; break;
            case '\f': out += "\\f"; break;
            case '\n': out += "\\n"; break;
            case '\r': out += "\\r"; break;
            case '\t': out += "\\t"; break;
            default:
                if (c < 0x20) {
                    char buf[7];
                    snprintf(buf, sizeof(buf), "\\u%04x", c);
                    out += buf;
                } else {
                    out += static_cast<char>(c);
                }
                break;
        }
    }
    return out;
}
} // namespace

// Global app pointer for graceful signal handling in container environments
static np::NovaBuilder* g_runningApp = nullptr;

void signalHandler(int signum) {
    std::cout << "\n[NovaCPP] Caught signal (" << signum << "). Initiating graceful drain..." << std::endl;
    if (g_runningApp) {
        g_runningApp->stop();
    }
}

// Forward declare the page functions from frontend/App.cpp
void renderHomePage(np::RenderContext& np);
void renderAboutPage(np::RenderContext& np);

int main() {
    // 0. Load .env configuration file if present
    np::loadEnv(".env");

    // Intercept SIGINT and SIGTERM for graceful shutdown
    std::signal(SIGINT, signalHandler);
#if defined(SIGTERM)
    std::signal(SIGTERM, signalHandler);
#endif

    np::NovaBuilder np;
    g_runningApp = &np;

    // Optional: Initialize distributed Redis session store if REDIS_URL is provided
    std::string redisUrl = np::getEnvOr("REDIS_URL", "");
    if (!redisUrl.empty()) {
        std::cout << "[NovaCPP] Initializing distributed Redis state adapter from REDIS_URL" << std::endl;
        np::useStateStore(np::RedisStateStore::fromUri(redisUrl));
    }
    
    // 1. Initialize SQLite Database Engine (reads DATABASE_URL or defaults to ./data/nova.db with WAL mode)
    Database::connect();
    Database::execute(
        "CREATE TABLE IF NOT EXISTS users ("
        "  id INTEGER PRIMARY KEY AUTOINCREMENT,"
        "  name TEXT NOT NULL,"
        "  email TEXT NOT NULL UNIQUE,"
        "  role TEXT DEFAULT 'developer'"
        ");"
    );

    // Seed initial demonstration records if table is fresh
    if (Database::query("SELECT id FROM users LIMIT 1").empty()) {
        Database::execute("INSERT INTO users (name, email, role) VALUES ('Ada Lovelace', 'ada@novacpp.dev', 'architect');");
        Database::execute("INSERT INTO users (name, email, role) VALUES ('Alan Turing', 'alan@novacpp.dev', 'core-dev');");
        Database::execute("INSERT INTO users (name, email, role) VALUES ('Margaret Hamilton', 'margaret@novacpp.dev', 'lead');");
    }

    Auth::initializeSessions();
    
    // 2. Register NovaCPP Documentation SPA Routes
    auto docsHandler = [](np::RenderContext& app, const std::map<std::string, std::string>&) {
        docs::renderDocsLayout(app);
    };
    np.route("/", docsHandler);
    np.route("/learn/:section", docsHandler);
    np.route("/learn/:section/:slug", docsHandler);
    np.route("/about", renderAboutPage);

    np.get("/llms.txt", [](const httplib::Request&, httplib::Response& res) {
        res.set_content(docs::getLlmsTxt(), "text/plain; charset=utf-8");
    });

    np.json("/api/search", [](const httplib::Request& req) -> np::JsonResponse {
        std::string q = req.has_param("q") ? req.get_param_value("q") : "";
        auto results = docs::searchDocs(q, 8);
        std::string json = "{\"results\":[";
        for (size_t i = 0; i < results.size(); ++i) {
            if (i > 0) json += ",";
            json += "{\"title\":\"" + escapeJsonStr(results[i].title) + "\""
                 +  ",\"section\":\"" + escapeJsonStr(results[i].section) + "\""
                 +  ",\"path\":\"" + escapeJsonStr(results[i].path) + "\""
                 +  ",\"snippet\":\"" + escapeJsonStr(results[i].snippet) + "\"}";
        }
        json += "]}";
        return np::JsonResponse::ok(json);
    });

    // 2b. Native REST API & JSON Endpoints
    np.json("/api/status", [](const httplib::Request&) -> np::JsonResponse {
        return np::JsonResponse::ok(R"({"status":"online","version":"2.1.0","framework":"NovaCPP"})");
    });

    np.json("/api/users", [](const httplib::Request&) -> np::JsonResponse {
        auto rows = Database::query("SELECT id, name, email, role FROM users;");
        std::string json = "{\"users\":[";
        for (size_t i = 0; i < rows.size(); ++i) {
            if (i > 0) json += ",";
            json += "{\"id\":" + rows[i]["id"] + ",\"name\":\"" + rows[i]["name"] + "\",\"email\":\"" + rows[i]["email"] + "\",\"role\":\"" + rows[i]["role"] + "\"}";
        }
        json += "]}";
        return np::JsonResponse::ok(json);
    });

    np.get("/api/ping", [](const httplib::Request&, httplib::Response& res) {
        res.set_content("pong", "text/plain");
    });

    // Asynchronous background task trigger demonstration
    np.onClick("async_job", [&np]() {
        np.enqueueTask([]() {
            std::this_thread::sleep_for(std::chrono::milliseconds(150));
        });
    });

    // 3. Start the Live Server on the Cloud-provided PORT (or default to 8080)
    int port = std::stoi(np::getEnvOr("PORT", "8080"));
    
    np.listen(port);
    
    return 0;
}
