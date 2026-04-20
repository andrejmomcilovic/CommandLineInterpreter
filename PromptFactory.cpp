#include "PromptFactory.h"
#include "RedirectParser.h"
#include "SyntaxError.h"
Command* PromptFactory::create(std::string rest, CommandIndicator indicator, const std::string& defaultFileName) {
	rest.erase(0, rest.find_first_not_of(" \t\n\r\f\v"));
	if (rest.empty()) {
		throw SyntaxError("prompt: missing argument");
	}
	std::string argument = RedirectParser::InputRedirecter(rest);
	return new Prompt(argument);
}