// Linked-List Task Manager - Backend (C++ HTTP server)
#include "../lib/httplib.h"
#include "TaskList.h"
#include <iostream>
#include <cstdlib>
#include <mutex>
#include <sstream>

static const std::string DB_FILE = "database/tasks.txt";
static const std::string FRONTEND_DIR = "frontend";

TaskList tasks;
std::mutex mtx;

static std::string esc(const std::string& s) {
    std::string r;
    for (char c : s) {
        switch (c) {
            case '"':  r += "\\\""; break;
            case '\\': r += "\\\\"; break;
            case '\n': r += "\\n";  break;
            case '\r': break;
            case '\t': r += "\\t";  break;
            default:   r += c;
        }
    }
    return r;
}

static std::string taskJson(const Task& t) {
    std::ostringstream o;
    o << "{\"id\":" << t.id << ",\"title\":\"" << esc(t.title) << "\",\"description\":\""
      << esc(t.description) << "\",\"priority\":" << t.priority << ",\"completed\":"
      << (t.completed ? "true" : "false") << "}";
    return o.str();
}

static std::string allJson() {
    std::vector<Task> v = tasks.toVector();
    std::ostringstream o;
    o << "[";
    for (size_t i = 0; i < v.size(); i++) {
        if (i) o << ",";
        o << taskJson(v[i]);
    }
    o << "]";
    return o.str();
}

static void reply(httplib::Response& res, int status, const std::string& body) {
    res.status = status;
    res.set_content(body, "application/json");
}

static std::string msg(bool ok, const std::string& m) {
    return std::string("{\"success\":") + (ok ? "true" : "false") + ",\"message\":\"" + esc(m) + "\"}";
}

int main() {
    tasks.loadFromFile(DB_FILE);
    httplib::Server svr;

    // CORS: agar frontend alag se (file ya doosre port se) khola jaye tab bhi chale
    svr.set_default_headers({
        {"Access-Control-Allow-Origin", "*"},
        {"Access-Control-Allow-Methods", "GET, POST, PUT, DELETE, OPTIONS"},
        {"Access-Control-Allow-Headers", "Content-Type"}
    });
    svr.Options(R"(.*)", [](const httplib::Request&, httplib::Response& res) {
        res.status = 204;
    });

    // Display Tasks
    svr.Get("/api/tasks", [](const httplib::Request&, httplib::Response& res) {
        std::lock_guard<std::mutex> lock(mtx);
        reply(res, 200, allJson());
    });

    // Search Task
    svr.Get(R"(/api/tasks/(\d+))", [](const httplib::Request& req, httplib::Response& res) {
        std::lock_guard<std::mutex> lock(mtx);
        Task* t = tasks.searchTask(std::stoi(req.matches[1]));
        if (!t) return reply(res, 404, msg(false, "Task not found"));
        reply(res, 200, taskJson(*t));
    });

    // Add Task / Insert Task (position ho to insert, warna end mein add)
    svr.Post("/api/tasks", [](const httplib::Request& req, httplib::Response& res) {
        std::lock_guard<std::mutex> lock(mtx);
        std::string title = req.get_param_value("title");
        std::string desc = req.get_param_value("description");
        int priority = req.has_param("priority") ? std::atoi(req.get_param_value("priority").c_str()) : 2;
        if (title.empty()) return reply(res, 400, msg(false, "Title is required"));

        std::string pos = req.get_param_value("position");
        if (!pos.empty()) {
            int newId = 0;
            if (!tasks.insertTask(std::atoi(pos.c_str()), title, desc, priority, newId))
                return reply(res, 400, msg(false, "Invalid position (1 to " + std::to_string(tasks.size() + 1) + ")"));
        } else {
            tasks.addTask(title, desc, priority);
        }
        tasks.saveToFile(DB_FILE);
        reply(res, 201, msg(true, "Task saved"));
    });

    // Delete Task
    svr.Delete(R"(/api/tasks/(\d+))", [](const httplib::Request& req, httplib::Response& res) {
        std::lock_guard<std::mutex> lock(mtx);
        if (!tasks.deleteTask(std::stoi(req.matches[1])))
            return reply(res, 404, msg(false, "Task not found"));
        tasks.saveToFile(DB_FILE);
        reply(res, 200, msg(true, "Task deleted"));
    });

    // Mark Completed
    svr.Put(R"(/api/tasks/(\d+)/complete)", [](const httplib::Request& req, httplib::Response& res) {
        std::lock_guard<std::mutex> lock(mtx);
        if (!tasks.markCompleted(std::stoi(req.matches[1])))
            return reply(res, 404, msg(false, "Task not found"));
        tasks.saveToFile(DB_FILE);
        reply(res, 200, msg(true, "Task completed"));
    });

    // Reverse List
    svr.Post("/api/reverse", [](const httplib::Request&, httplib::Response& res) {
        std::lock_guard<std::mutex> lock(mtx);
        tasks.reverse();
        tasks.saveToFile(DB_FILE);
        reply(res, 200, msg(true, "List reversed"));
    });

    // Save Tasks
    svr.Post("/api/save", [](const httplib::Request&, httplib::Response& res) {
        std::lock_guard<std::mutex> lock(mtx);
        bool ok = tasks.saveToFile(DB_FILE);
        reply(res, ok ? 200 : 500, msg(ok, ok ? "Tasks saved to file" : "Could not write file"));
    });

    // Load Tasks
    svr.Post("/api/load", [](const httplib::Request&, httplib::Response& res) {
        std::lock_guard<std::mutex> lock(mtx);
        bool ok = tasks.loadFromFile(DB_FILE);
        reply(res, ok ? 200 : 404, msg(ok, ok ? "Tasks loaded from file" : "Save file not found"));
    });

    // Frontend files serve karna
    svr.set_mount_point("/", FRONTEND_DIR);

    std::cout << "==========================================\n";
    std::cout << " Task Manager chal gaya hai!\n";
    std::cout << " Browser mein kholein: http://localhost:3000\n";
    std::cout << " (Band karne ke liye is window ko close karein)\n";
    std::cout << "==========================================\n";
    if (!svr.listen("0.0.0.0", 3000)) {
        std::cerr << "Port 3000 busy hai ya server start nahi hua. Doosre program ko band karein.\n";
        return 1;
    }
    return 0;
}
