#include "RmFactory.h"
#include "RedirectParser.h"
#include "SyntaxError.h"
Command* RmFactory::create(std::string rest, CommandIndicator indicator, const std::string& defaultFileName) {
	std::string argument;
	rest.erase(0, rest.find_first_not_of(" \t\n\r\f\v"));
	if (rest.empty()) {
		throw SyntaxError("rm: missing filename");
	}
	return new Rm(rest);
}