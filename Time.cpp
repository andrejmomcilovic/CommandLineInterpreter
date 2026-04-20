#include "Time.h"
#include <iostream>
#include <chrono>
#include <ctime>
#include <iomanip>

void Time::execute() {
    auto now = std::chrono::system_clock::now();
    std::time_t timeNow = std::chrono::system_clock::to_time_t(now);

    std::tm localTime;
    localtime_s(&localTime, &timeNow);

    *stream << std::put_time(&localTime, "%H.%M.%S") << '\n';
}