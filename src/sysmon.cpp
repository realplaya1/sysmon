#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <thread>
#include <chrono>
#include "webview.h"
#include <filesystem>
#include <nlohmann/json.hpp>

using json = nlohmann::json;

static long long prev_idle = 0;
static long long prev_total = 0;

double getCpuUsage() {
    std::ifstream file("/proc/stat");
    std::string line;
    std::getline(file, line);
    std::istringstream iss(line);
    
    std::string cpu;
    long long user, nice, system, idle, iowait, irq, softirq, steal;
    iss >> cpu >> user >> nice >> system >> idle >> iowait >> irq >> softirq >> steal;
    
    long long current_idle = idle + iowait;
    long long current_non_idle = user + nice + system + irq + softirq + steal;
    long long current_total = current_idle + current_non_idle;
    
    long long total_diff = current_total - prev_total;
    long long idle_diff = current_idle - prev_idle;
    
    prev_total = current_total;
    prev_idle = current_idle;
    
    if (total_diff == 0) return 0.0;
    return (double)(total_diff - idle_diff) / total_diff * 100.0;
}

json getMemData() {
    std::ifstream file("/proc/meminfo");
    std::string line;
    long long total = 0, available = 0;
    
    while (std::getline(file, line)) {
        if (line.find("MemTotal:") == 0) {
            sscanf(line.c_str(), "MemTotal: %lld kB", &total);
        } else if (line.find("MemAvailable:") == 0) {
            sscanf(line.c_str(), "MemAvailable: %lld kB", &available);
        }
    }
    
    long long used = total - available;
    double percent = total > 0 ? (double)used / total * 100.0 : 0.0;
    
    return {
        {"total_mb", total / 1024},
        {"used_mb", used / 1024},
        {"percent", percent}
    };
}

int main() {
    getCpuUsage(); 
    
    webview::webview w(false, nullptr);
    w.set_title("System Resource Monitor");
    w.set_size(600, 400, WEBVIEW_HINT_NONE);

    // JS: window.getSysStats()
    w.bind("getSysStats", [&](const std::string& req) -> std::string {
        json response;
        response["cpu"]["percent"] = getCpuUsage();
        response["memory"] = getMemData();
        return response.dump();
    });

    std::filesystem::path exe_path = std::filesystem::read_symlink("/proc/self/exe");
    
    // корневая папка проекта и до хтмл
    std::filesystem::path html_path = exe_path.parent_path().parent_path() / "frontend" / "index.html";

    std::string file_uri = "file://" + html_path.string();
    w.navigate(file_uri);
    
    w.run();
    return 0;
}