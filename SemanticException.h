#pragma once
#include <exception>
#include <string>

// Sematicka greska npr komanda ima i argument i redirekciju ulaznog toka,
// ili komanda ciji je ulazni/izlazni tok vezan u cevovod i definisan na drugi nacin
class SemanticException : public std::exception {
private:
	std::string Message;
public:
	SemanticException(const std::string& msg) : Message("Semantic error: " + msg) {}
	const char* what() const noexcept override {
		return Message.c_str();
	}
};
