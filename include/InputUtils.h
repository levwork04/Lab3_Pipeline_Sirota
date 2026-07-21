#pragma once

#include <iostream>
#include <limits>
#include <string>

// Safe console input helpers (reject invalid / non-numeric input)
namespace InputUtils {

inline void clearInputBuffer() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

inline int readInt(const std::string& prompt, int minValue, int maxValue) {
    while (true) {
        std::cout << prompt;
        int value = 0;
        if (std::cin >> value) {
            if (value >= minValue && value <= maxValue) {
                clearInputBuffer();
                return value;
            }
            std::cout << "Value must be in range [" << minValue << "; " << maxValue << "].\n";
        } else {
            std::cout << "Invalid number. Try again.\n";
            clearInputBuffer();
        }
    }
}

inline double readDouble(const std::string& prompt, double minValue, double maxValue) {
    while (true) {
        std::cout << prompt;
        double value = 0.0;
        if (std::cin >> value) {
            if (value >= minValue && value <= maxValue) {
                clearInputBuffer();
                return value;
            }
            std::cout << "Value must be in range [" << minValue << "; " << maxValue << "].\n";
        } else {
            std::cout << "Invalid number. Try again.\n";
            clearInputBuffer();
        }
    }
}

inline std::string readLine(const std::string& prompt) {
    std::cout << prompt;
    std::string line;
    std::getline(std::cin, line);
    while (line.empty()) {
        std::cout << "Empty string is not allowed. " << prompt;
        std::getline(std::cin, line);
    }
    return line;
}

}  // namespace InputUtils
