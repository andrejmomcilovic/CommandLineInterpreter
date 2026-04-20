#include "WcFactory.h"
#include "RedirectParser.h"
#include "SyntaxError.h"
#include "SemanticException.h"
Command* WcFactory::create(std::string rest, CommandIndicator indicator, const std::string& defaultFileName) {
	rest.erase(0, rest.find_first_not_of(" \t\n\r\f\v"));
	if (rest.empty()) {
		throw SyntaxError("wc: missing option (-w or -c)");
	}
	std::istringstream iss2(rest);
	std::string type, restAfterType, argument;
	iss2 >> type;
	if (type != "-w" && type != "-c") {
		throw SyntaxError("wc: unknown option " + type + " (expected -w or -c)");
	}
	std::getline(iss2, restAfterType);
	restAfterType.erase(0, restAfterType.find_first_not_of(" \t\n\r\f\v"));
	// U pipeu ne prva komanda ne sme imati argument
	if (!shouldReadInput(indicator) && !restAfterType.empty()) {
		std::string tmp = restAfterType;
		size_t pos = tmp.find_first_of(">");
		std::string beforeRedirect = (pos != std::string::npos) ? tmp.substr(0, pos) : tmp;
		beforeRedirect.erase(beforeRedirect.find_last_not_of(" \t\n\r\f\v") + 1);
		if (!beforeRedirect.empty()) {
			throw SemanticException("wc: command in pipe cannot have input argument");
		}
	}
	if (shouldReadInput(indicator))
		argument = RedirectParser::InputRedirecter(restAfterType);
	Writer* w = createWriter(restAfterType, indicator, defaultFileName);
	return new Wc(type, argument, w);
}