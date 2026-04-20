#include "DateFactory.h"
#include "RedirectParser.h"
Command* DateFactory::create(std::string rest, CommandIndicator indicator, const std::string& defaultFileName) {
	rest.erase(0, rest.find_first_not_of(" \t\n\r\f\v"));
	Writer* w = createWriter(rest, indicator, defaultFileName);
	return new Date(w);
}