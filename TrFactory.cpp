#include "TrFactory.h"
#include "RedirectParser.h"
#include "SyntaxError.h"
#include "SemanticException.h"
Command* TrFactory::create(std::string rest, CommandIndicator indicator, const std::string& defaultFileName) {
	std::string argument, what, with;
	rest.erase(0, rest.find_first_not_of(" \t\n\r\f\v"));


	// U pipeu ne prva komanda ne sme imati argument
	if (!shouldReadInput(indicator) && !rest.empty() && rest[0] != '-') {
		throw SemanticException("tr: command in pipe cannot have input argument");
	}

	if (shouldReadInput(indicator) && !rest.empty()) {
		if (rest[0] == '"') {
			//argument u navodnicima nadjemo prvi zatvarajuci navodnik
			int pos = rest.find('"', 1);
			if (pos != std::string::npos) {
				argument = rest.substr(1, pos - 1);
				rest = rest.substr(pos + 1);
				rest.erase(0, rest.find_first_not_of(" \t\n\r\f\v"));
			}
		}
		else if (rest[0] == '<') {
			//ulazna redirekcija
			argument = RedirectParser::InputRedirecter(rest);
		}
		else if (rest[0] != '-') {
			int pos = rest.find_first_of(" \t-");
			if (pos != std::string::npos) {
				std::string fileName = rest.substr(0, pos);
				argument = RedirectParser::ReadFile(fileName);
				rest = rest.substr(pos);
				rest.erase(0, rest.find_first_not_of(" \t\n\r\f\v"));
			}
			else {
				argument = RedirectParser::ReadFile(rest);
				rest.clear();
			}
		}
		else {
			argument = RedirectParser::ReadFile("");
		}
	}

	//parsiramo -"what"
	rest.erase(0, rest.find_first_not_of(" \t\n\r\f\v"));
	if (!rest.empty() && rest[0] == '-') {
		rest = rest.substr(1);
		if (!rest.empty() && rest[0] == '"') {
			int pos = rest.find('"', 1);
			if (pos != std::string::npos) {
				what = rest.substr(1, pos - 1);
				rest = rest.substr(pos + 1);
				rest.erase(0, rest.find_first_not_of(" \t\n\r\f\v"));
			}
			else {
				throw SyntaxError("tr: missing closing quote for -\"what\"");
			}
		}
		else {
			throw SyntaxError("tr: expected quote after - for search string");
		}
	}
	else if (rest.empty() || rest[0] != '>') {
		throw SyntaxError("tr: missing -\"what\" parameter");
	}

	//parsiramo opciono "with"
	if (!rest.empty() && rest[0] == '"') {
		int pos = rest.find('"', 1);
		if (pos != std::string::npos) {
			with = rest.substr(1, pos - 1);
			rest = rest.substr(pos + 1);
			rest.erase(0, rest.find_first_not_of(" \t\n\r\f\v"));
		}
	}

	Writer* w = createWriter(rest, indicator, defaultFileName);
	return new Tr(argument, what, with, w);
}