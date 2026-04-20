#pragma once
#include <exception>
#include <string>
#include <vector>

class LexicalException : public std::exception {
private:
	std::string Message;
public:
	LexicalException(const std::string& line, const std::vector<int>& positions) {
		Message = "Error - unexpected characters:\n";
		Message += line + "\n";
		for (int i = 0; i < (int)line.size(); i++) {
			bool found = false;
			for (int pos : positions) {
				if (pos == i) { found = true; break; }
			}
			Message += (found ? '^' : ' ');
		}
	}
	const char* what() const noexcept override {
		return Message.c_str();
	}
};
