#include "Date.h"
#include <iostream>
#include <chrono>
#include <format>
void Date::execute() {
	auto now = std::chrono::system_clock::now();
	*stream << std::format("{:%d.%m.%Y}", now) << '\n';
}
