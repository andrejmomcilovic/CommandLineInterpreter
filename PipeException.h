#pragma once
#include <exception>
#include <string>

class PipeException : public std::exception {
private:
	std::string Message;
public:
	PipeException(const std::string& cmd) : Message("Command " + cmd + " cannot be in the pipe") {};
	const char* what() const noexcept override {
		return Message.c_str();
	}
};