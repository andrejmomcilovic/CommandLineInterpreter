#include "HeadFactory.h"
#include "RedirectParser.h"
#include "SyntaxError.h"
#include "SemanticException.h"
Command* HeadFactory::create(std::string rest, CommandIndicator indicator, const std::string& defaultFileName) {
	rest.erase(0, rest.find_first_not_of(" \t\n\r\f\v"));
	if (rest.empty()) {
		throw SyntaxError("head: missing option -nCOUNT");
	}
	std::istringstream iss2(rest);
	std::string type, restAfterType, argument;
	iss2 >> type;
	if (type.size() < 3 || type[0] != '-' || type[1] != 'n') {
		throw SyntaxError("head: invalid option " + type + " (expected -nCOUNT)");
	}
	std::string countStr = type.substr(2);
	if (countStr.empty() || countStr.size() > 5) {
		throw SyntaxError("head: count must be 1-5 decimal digits after -n");
	}
	for (char c : countStr) {
		if (!std::isdigit((unsigned char)c)) {
			throw SyntaxError("head: non-digit character in count: " + countStr);
		}
	}
	int count = atoi(countStr.c_str());
	std::getline(iss2, restAfterType);
	restAfterType.erase(0, restAfterType.find_first_not_of(" \t\n\r\f\v"));
	// U pipe-u (ne prva komanda) ne sme imati argument
	if (!shouldReadInput(indicator) && !restAfterType.empty()) {
		std::string tmp = restAfterType;
		size_t pos = tmp.find_first_of(">");
		std::string beforeRedirect = (pos != std::string::npos) ? tmp.substr(0, pos) : tmp;
		beforeRedirect.erase(beforeRedirect.find_last_not_of(" \t\n\r\f\v") + 1);
		if (!beforeRedirect.empty()) {
			throw SemanticException("head: command in pipe cannot have input argument");
		}
	}
	if (shouldReadInput(indicator))
		argument = RedirectParser::InputRedirecter(restAfterType);
	Writer* w = createWriter(restAfterType, indicator, defaultFileName);
	return new Head(count, argument, w);
}