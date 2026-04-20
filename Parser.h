#pragma once
#include <string>
#include <map>
#include "CommandFactory.h"
//forward declaration
class Command;

//Singleton klasa zaduzena za parsiranje komandne linije

class Parser
{
public:

	static Parser& getInstance();

	//Parsira i kreira odgovarajucu komandu na osnovu ulaznog stringa
	Command* Parse(std::string input, CommandIndicator indicator = regularCommand, const std::string& defaultFileName = "");

	Parser(const Parser&) = delete;
	Parser& operator=(const Parser&) = delete;

private:
	std::map<std::string, CommandFactory*> factories;  //map of commands
	Parser();
	~Parser();
};

