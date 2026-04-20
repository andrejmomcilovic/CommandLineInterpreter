#include "Parser.h"
#include "LexicalAnalyzer.h"
#include "PipeCommand.h"
#include "UnknownCommand.h"
#include <sstream>
#include <vector>
#include <string>
//including command factories
#include "CommandFactory.h"
#include "EchoFactory.h"
#include "DateFactory.h"
#include "TimeFactory.h"
#include "TouchFactory.h"
#include "WcFactory.h"
#include "HeadFactory.h"
#include "TrFactory.h"
#include "BatchFactory.h"
#include "RmFactory.h"
#include "PromptFactory.h"
#include "TruncateFactory.h"

Parser& Parser::getInstance() {
	static Parser instance;
	return instance;
}

Parser::Parser() {
	factories["echo"] = new EchoFactory();
	factories["date"] = new DateFactory();
	factories["time"] = new TimeFactory();
	factories["touch"] = new TouchFactory();
	factories["wc"] = new WcFactory();
	factories["head"] = new HeadFactory();
	factories["tr"] = new TrFactory();
	factories["batch"] = new BatchFactory();
	factories["rm"] = new RmFactory();
	factories["prompt"] = new PromptFactory();
	factories["truncate"] = new TruncateFactory();
}

Parser::~Parser() {
	for (auto& pair : factories) {
		delete pair.second;
	}
}

//Provera da li postoji pipe van navodnika
static bool containsPipe(const std::string& input) {
	bool inQuotes = false;
	for (char c : input) {
		if (c == '"') inQuotes = !inQuotes;
		if (c == '|' && !inQuotes) return true;
	}
	return false;
}



static std::vector<std::string> splitPipe(const std::string& input) {
	std::vector<std::string> parts;
	bool inQuotes = false;
	std::string current;
	for (char c : input) {
		if (c == '"') {
			inQuotes = !inQuotes;
			current += c;
		}
		else if (c == '|' && !inQuotes) {
			parts.push_back(current);
			current.clear();
		}
		else {
			current += c;
		}
	}
	if (!current.empty()) parts.push_back(current);
	return parts;
}




Command* Parser::Parse(std::string input, CommandIndicator indicator, const std::string& defaultFileName) {
	LexicalAnalyzer::check(input);
	std::istringstream iss(input);
	std::string command, rest;
	iss >> command;
	std::getline(iss, rest);

	//cevovod - razdvajamo na podkomande
	if (containsPipe(input)) {
		return new PipeCommand(splitPipe(input));
	}

	auto it = factories.find(command);
	if (it != factories.end()) {
		return it->second->create(rest, indicator, defaultFileName);
	}
	

	throw UnknownCommand(command);
}
