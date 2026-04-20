#pragma once
#include <exception>
#include <string>

// Obrada gresaka pri izvrsavanju, fajl vec postoji u touch, itd.
class ExecutionException : public std::exception {
private:
	std::string Message;
public:
	ExecutionException(const std::string& cmd, const std::string& reason)
		: Message("Execution error in " + cmd + ": " + reason) {}
	const char* what() const noexcept override {
		return Message.c_str();
	}
};
