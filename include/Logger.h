#pragma once

#include <fstream>
#include <string>

class Logger {
public:
    explicit Logger(const std::string& logFilePath = "actions.log");

    void info(const std::string& message);
    void error(const std::string& message);

private:
    void write(const std::string& level, const std::string& message);

    std::string logFilePath_;
};
