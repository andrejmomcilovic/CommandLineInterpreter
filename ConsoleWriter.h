#pragma once
#include "Writer.h"
#include <iostream>
class ConsoleWriter : public Writer {
private:
	char lastChar = 0;
public:
	inline void write(const std::string& text) override {
		std::cout << text;
		if (!text.empty()) lastChar = text.back();
	}
	~ConsoleWriter() override {
		if (lastChar != 0 && lastChar != '\n')
			std::cout << '\n';
	}
};