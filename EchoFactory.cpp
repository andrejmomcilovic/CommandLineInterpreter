#include "EchoFactory.h"
#include "RedirectParser.h"
#include "SemanticException.h"
Command* EchoFactory::create(std::string rest, CommandIndicator indicator, const std::string& defaultFileName) {
	std::string argument;
	rest.erase(0, rest.find_first_not_of(" \t\n\r\f\v"));
	// U pipe-u (ne prva komanda) ne sme imati argument koji definise ulazni tok
	if (!shouldReadInput(indicator) && !rest.empty()) {
		// Proveravamo da li postoji argument pre izlazne redirekcije
		std::string tmp = rest;
		size_t pos = tmp.find_first_of(">");
		std::string beforeRedirect = (pos != std::string::npos) ? tmp.substr(0, pos) : tmp;
		beforeRedirect.erase(beforeRedirect.find_last_not_of(" \t\n\r\f\v") + 1);
		if (!beforeRedirect.empty()) {
			throw SemanticException("echo: command in pipe cannot have input argument");
		}
	}
	if (shouldReadInput(indicator))
		argument = RedirectParser::InputRedirecter(rest);
	Writer* w = createWriter(rest, indicator, defaultFileName);
	return new Echo(argument, w);
}