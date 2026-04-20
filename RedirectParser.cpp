#include "RedirectParser.h"
#include "Reader.h"
#include "FileReader.h"
#include "ConsoleReader.h"
#include "Writer.h"
#include "ConsoleWriter.h"
#include "FileWriter.h"
#include <iostream>

std::string RedirectParser::ReadFile(const std::string& fileName) {
	std::string result = "";
	Reader* f;
	if (!fileName.empty()) f = new FileReader(fileName);
	else f = new ConsoleReader();
	bool first = true;
	while (!f->isEOF()) {
		if (first) first = false;
		else result += "\n";
		result += f->readLine();
	}
	delete f;
	if (fileName.empty()) std::cin.clear();
	return result;
}
//ulazna redirekcija
std::string RedirectParser::InputRedirecter(std::string& rest) {
	std::string argument;
	if (rest.empty()) {
		argument = ReadFile("");
		return argument;
	}
	if (rest[0] == '"' && rest[rest.size() - 1] == '"') {
		argument = rest.substr(1, rest.size() - 2);
		rest.clear();
	}
	else if (rest[0] == '"') {
		int pos = rest.rfind('"');
		argument = rest.substr(1, pos - 1);
		rest = rest.substr(pos + 1);
		rest.erase(0, rest.find_first_not_of(" \t\n\r\f\v"));
	}
	else if (rest[0] == '<') {
		rest = rest.substr(1);
		rest.erase(0, rest.find_first_not_of(" \t\n\r\f\v"));

		int pos = rest.find(">");

		if (pos != std::string::npos) {
			std::string fileName = rest.substr(0, pos);
			size_t end = fileName.find_last_not_of(" \t\n\r\f\v");
			if (end != std::string::npos) fileName = fileName.substr(0, end + 1);
			argument = ReadFile(fileName);
			rest = rest.substr(pos);
		}
		else {
			argument = ReadFile(rest);
			rest.clear();
		}
	}
	else {
		//ime fajla bez navodnika
		int pos = rest.find_first_of("<>");
		if (pos != std::string::npos) {
			std::string fileName = rest.substr(0, pos);
			size_t end = fileName.find_last_not_of(" \t\n\r\f\v");
			if (end != std::string::npos) fileName = fileName.substr(0, end + 1);
			argument = ReadFile(fileName);
			rest = rest.substr(pos);
		}
		else {
			argument = ReadFile(rest);
			rest.clear();
		}
	}
	return argument;
}
//izlazna redirekcija
Writer* RedirectParser::OutputRedirecter(std::string& rest, const std::string& defaultOutputFile) {
	Writer* w = nullptr;
	if (!rest.empty() && rest[0] == '>' && rest.size() > 1 && rest[1] == '>') {
		rest = rest.substr(2);
		rest.erase(0, rest.find_first_not_of(" \t\n\r\f\v"));
		w = new FileWriter(rest, true);
	}
	else if (!rest.empty() && rest[0] == '>') {
		rest = rest.substr(1);
		rest.erase(0, rest.find_first_not_of(" \t\n\r\f\v"));
		w = new FileWriter(rest);
	}

	if (!w) {
		if (defaultOutputFile != "") {
			w = new FileWriter(defaultOutputFile);
		}
		else w = new ConsoleWriter();
	}  
	return w;
}
