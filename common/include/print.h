#pragma once

#include <cstdlib>
#include <iostream>
#include <string>

namespace common {

enum class Color { Red, Green, Yellow, Blue, Magenta, Cyan };

inline std::string colorize(const std::string& text, Color c) {
    const char* code = "\033[0m";
    switch (c) {
        case Color::Red:     code = "\033[31m"; break;
        case Color::Green:   code = "\033[32m"; break;
        case Color::Yellow:  code = "\033[33m"; break;
        case Color::Blue:    code = "\033[34m"; break;
        case Color::Magenta: code = "\033[35m"; break;
        case Color::Cyan:    code = "\033[36m"; break;
    }
    return std::string(code) + text + "\033[0m";
}

inline void banner(const std::string& title) {
    const int width = 60;
    const int pad = (width - 4 - static_cast<int>(title.size())) / 2;
    std::cout << "\n+" << std::string(width - 2, '-') << "+\n";
    std::cout << "| " << std::string(pad, ' ') << title
              << std::string(width - 4 - pad - static_cast<int>(title.size()), ' ')
              << " |\n";
    std::cout << "+" << std::string(width - 2, '-') << "+\n\n";
}

inline void separator(char ch = '-', int width = 60) {
    std::cout << std::string(width, ch) << "\n";
}

template <typename T>
inline void print_result(const std::string& key, const T& value) {
    std::cout << "  " << key << ": " << value << "\n";
}

template <typename Range>
void print_container(const std::string& label, const Range& range) {
    std::cout << label << ": [";
    bool first = true;
    for (const auto& elem : range) {
        if (!first) std::cout << ", ";
        std::cout << elem;
        first = false;
    }
    std::cout << "]\n";
}

inline void pass(const std::string& msg) {
    std::cout << colorize("[PASS] " + msg, Color::Green) << "\n";
}

inline void fail(const std::string& msg) {
    std::cout << colorize("[FAIL] " + msg, Color::Red) << "\n";
}

inline void check(bool condition, const std::string& msg) {
    if (condition) {
        pass(msg);
    } else {
        fail(msg);
        std::cout << "  -> 断言失败，程序中止\n";
        std::exit(1);
    }
}

} // namespace common