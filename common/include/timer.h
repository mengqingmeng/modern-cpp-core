#pragma once

#include <chrono>
#include <string>

namespace common {

/// 简单计时器：构造时自动开始，调用 elapsed() 获取耗时
class Timer {
public:
    Timer() : start_(std::chrono::steady_clock::now()) {}

    /// 已流逝的毫秒数（double，保留微秒精度）
    double elapsed_ms() const {
        auto now = std::chrono::steady_clock::now();
        return std::chrono::duration<double, std::milli>(now - start_).count();
    }

    /// 已流逝的秒数
    double elapsed_s() const {
        return elapsed_ms() / 1000.0;
    }

    /// 重置计时（重新开始）
    void reset() {
        start_ = std::chrono::steady_clock::now();
    }

    /// 人类可读的耗时字符串，如 "1.234 ms" / "2.500 s"
    std::string elapsed_str() const {
        double ms = elapsed_ms();
        if (ms < 1.0) {
            return std::to_string(ms * 1000.0) + " us";
        } else if (ms < 1000.0) {
            return std::to_string(ms) + " ms";
        } else {
            return std::to_string(ms / 1000.0) + " s";
        }
    }

private:
    std::chrono::time_point<std::chrono::steady_clock> start_;
};

/// RAII 作用域计时器：作用域结束时自动打印耗时
/// 用法：
///   {
///       ScopedTimer st("sort 1M elements");
///       std::sort(...);
///   }  // 输出: [sort 1M elements] took 123.45 ms
class ScopedTimer {
public:
    explicit ScopedTimer(std::string label)
        : label_(std::move(label)),
          start_(std::chrono::steady_clock::now()) {}

    ~ScopedTimer() {
        auto now = std::chrono::steady_clock::now();
        double ms = std::chrono::duration<double, std::milli>(now - start_).count();
        std::printf("[%s] took %.3f ms\n", label_.c_str(), ms);
    }

    // 不可拷贝、不可移动（RAII 语义）
    ScopedTimer(const ScopedTimer&) = delete;
    ScopedTimer& operator=(const ScopedTimer&) = delete;

private:
    std::string label_;
    std::chrono::time_point<std::chrono::steady_clock> start_;
};

} // namespace common