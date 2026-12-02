#ifndef TIME_H
#define TIME_H

#include <chrono>
#include <iomanip>
#include <iostream>
#include <ratio>
#include <string>
#include <utility>

class ScopedTimeLog {
 public:
  ScopedTimeLog(std::string label) :
      label_(std::move(label)), start_time_(std::chrono::steady_clock::now()) {}

  ~ScopedTimeLog() {
    auto end_time = std::chrono::steady_clock::now();
    auto elapsed = end_time - start_time_;
    std::chrono::duration<double, std::milli> duration = elapsed;
    if (label_.empty()) {
      std::cout << std::fixed << std::setprecision(3) << "duration = " << duration.count()
                << " ms\n";
    } else {
      std::cout << std::fixed << std::setprecision(3) << label_
                << " : duration = " << duration.count() << " ms\n";
    }
  }

  ScopedTimeLog(const ScopedTimeLog&) = delete;
  ScopedTimeLog(ScopedTimeLog&&) = delete;
  ScopedTimeLog& operator=(const ScopedTimeLog&) = delete;
  ScopedTimeLog& operator=(ScopedTimeLog&&) = delete;

 private:
  std::string label_;
  std::chrono::steady_clock::time_point start_time_;
};

#endif  // TIME_H