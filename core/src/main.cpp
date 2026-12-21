#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include <algorithm>
#include <cctype>
#include <iomanip>
#include "process.h"
#include "scheduler.h"

// Simple helpers to extract values from compact JSON stdin without external libs
static std::string readAllStdin() {
    std::ostringstream ss;
    ss << std::cin.rdbuf();
    return ss.str();
}

static std::string extractString(const std::string& json, const std::string& key, const std::string& def = "") {
    std::string pattern = "\"" + key + "\"";
    size_t pos = json.find(pattern);
    if (pos == std::string::npos) return def;
    pos = json.find(':', pos + pattern.size());
    if (pos == std::string::npos) return def;
    pos = json.find('"', pos + 1);
    if (pos == std::string::npos) return def;
    size_t end = json.find('"', pos + 1);
    if (end == std::string::npos) return def;
    return json.substr(pos + 1, end - pos - 1);
}

static int extractInt(const std::string& json, const std::string& key, int def = 0) {
    std::string pattern = "\"" + key + "\"";
    size_t pos = json.find(pattern);
    if (pos == std::string::npos) return def;
    pos = json.find(':', pos + pattern.size());
    if (pos == std::string::npos) return def;
    pos++;
    while (pos < json.size() && std::isspace(static_cast<unsigned char>(json[pos]))) pos++;
    size_t end = pos;
    if (end < json.size() && json[end] == '-') end++;
    while (end < json.size() && std::isdigit(static_cast<unsigned char>(json[end]))) end++;
    if (end == pos) return def;
    return std::stoi(json.substr(pos, end - pos));
}

static std::vector<Process> extractProcesses(const std::string& json) {
    std::vector<Process> list;
    size_t keyPos = json.find("\"processes\"");
    if (keyPos == std::string::npos) return list;
    size_t arrStart = json.find('[', keyPos);
    size_t arrEnd = json.find(']', arrStart);
    if (arrStart == std::string::npos || arrEnd == std::string::npos) return list;

    size_t pos = arrStart;
    while (true) {
        size_t objStart = json.find('{', pos);
        if (objStart == std::string::npos || objStart >= arrEnd) break;
        size_t objEnd = json.find('}', objStart);
        if (objEnd == std::string::npos || objEnd > arrEnd) break;

        std::string obj = json.substr(objStart, objEnd - objStart + 1);
        Process p{};
        p.pid = extractInt(obj, "id", static_cast<int>(list.size()) + 1);
        p.arrivalTime = extractInt(obj, "arrivalTime", 0);
        p.burstTime = extractInt(obj, "burstTime", 1);
        p.priority = extractInt(obj, "priority", 0);
        p.completionTime = 0;
        p.turnaroundTime = 0;
        p.waitingTime = 0;
        p.responseTime = 0;
        list.push_back(p);

        pos = objEnd + 1;
    }
    return list;
}

static std::string toLower(std::string s) {
    std::transform(s.begin(), s.end(), s.begin(), [](unsigned char c) { return std::tolower(c); });
    return s;
}

int main() {
    std::string input = readAllStdin();
    if (input.empty()) {
        std::cout << "{\"error\":\"Empty input\"}\n";
        return 1;
    }

    std::string algo = toLower(extractString(input, "algorithm", "fcfs"));
    int timeQuantum = extractInt(input, "timeQuantum", 2);
    std::vector<Process> processes = extractProcesses(input);

    if (processes.empty()) {
        std::cout << "{\"error\":\"No processes provided\"}\n";
        return 1;
    }

    for (const auto& p : processes) {
        if (p.burstTime <= 0 || p.arrivalTime < 0) {
            std::cout << "{\"error\":\"Invalid arrivalTime or burstTime\"}\n";
            return 1;
        }
    }

    if (algo == "fcfs") {
        fcfs(processes);
    } else if (algo == "sjf") {
        sjf(processes);
    } else if (algo == "rr" || algo == "roundrobin") {
        if (timeQuantum <= 0) {
            std::cout << "{\"error\":\"timeQuantum must be > 0\"}\n";
            return 1;
        }
        roundRobin(processes, timeQuantum);
    } else if (algo == "priority") {
        priorityScheduling(processes);
    } else if (algo == "srtf") {
        srtf(processes);
    } else if (algo == "preemptive_priority" || algo == "preemptivepriority") {
        preemptivePriority(processes);
    } else {
        std::cout << "{\"error\":\"Unknown algorithm\"}\n";
        return 1;
    }

    double totalWT = 0.0, totalTAT = 0.0, totalRT = 0.0;
    for (const auto& p : processes) {
        totalWT += p.waitingTime;
        totalTAT += p.turnaroundTime;
        totalRT += p.responseTime;
    }
    double n = static_cast<double>(processes.size());

    std::cout << std::fixed << std::setprecision(2);
    std::cout << "{";
    std::cout << "\"algorithm\":\"" << algo << "\",";
    std::cout << "\"avgWaitingTime\":" << (totalWT / n) << ",";
    std::cout << "\"avgTurnaroundTime\":" << (totalTAT / n) << ",";
    std::cout << "\"avgResponseTime\":" << (totalRT / n) << ",";
    std::cout << "\"processes\":[";
    for (size_t i = 0; i < processes.size(); ++i) {
        const auto& p = processes[i];
        std::cout << "{"
                  << "\"id\":" << p.pid << ","
                  << "\"arrivalTime\":" << p.arrivalTime << ","
                  << "\"burstTime\":" << p.burstTime << ","
                  << "\"priority\":" << p.priority << ","
                  << "\"completionTime\":" << p.completionTime << ","
                  << "\"turnaroundTime\":" << p.turnaroundTime << ","
                  << "\"waitingTime\":" << p.waitingTime << ","
                  << "\"responseTime\":" << p.responseTime
                  << "}";
        if (i + 1 < processes.size()) std::cout << ",";
    }
    std::cout << "]}\n";
    return 0;
}
