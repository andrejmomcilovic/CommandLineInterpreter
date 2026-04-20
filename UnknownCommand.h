#pragma once
#include <exception>
#include <string>

class UnknownCommand : public std::exception {
private:
	std::string Message;

public:
	//mozemo overrajdovati ovaj konstruktor
	UnknownCommand(const std::string& cmd) : Message("Unknown command: " + cmd) {};
	const char* what() const noexcept override {
		return Message.c_str();
	}
};