#include "Logger.h"

#include <chrono>
#include <ctime>
#include <fstream>
#include <iostream>
#include <sstream>

Logger::Logger(const std::string& logFilePath) : logFilePath_(logFilePath) {}

void Logger::info(const std::string& message) {
    write("INFO", message);
}

void Logger::error(const std::string& message) {
    write("ERROR", message);
}

void Logger::write(const std::string& level, const std::string& message) {
    const auto now = std::chrono::system_clock::now();
    const std::time_t time = std::chrono::system_clock::to_time_t(now);

    std::ostringstream line;
    line << std::ctime(&time);
    std::string timestamp = line.str();
    if (!timestamp.empty() && timestamp.back() == '\n') {
        timestamp.pop_back();
    }

    const std::string record = "[" + timestamp + "] [" + level + "] " + message;

    std::ofstream out(logFilePath_, std::ios::app);
    if (out) {
        out << record << '\n';
    }
    std::cout << "[log] " << record << '\n';
}
