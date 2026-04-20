#pragma once
#include <exception>
#include <string>

// Greske koje je prijavio operativni sistem tokom izvrsavanja komande
// Npr fajl ne postoji, greska u pravima pristupa, greska pri otvaranju fajla
class FileException : public std::exception {
private:
	std::string Message;
public:
	FileException(const std::string& filename, const std::string& reason)
		: Message("File error (" + filename + "): " + reason) {}
	const char* what() const noexcept override {
		return Message.c_str();
	}
};
