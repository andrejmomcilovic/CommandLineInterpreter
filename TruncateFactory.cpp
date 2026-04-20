#include "TruncateFactory.h"
#include "RedirectParser.h"
#include "SyntaxError.h"
Command* TruncateFactory::create(std::string rest, CommandIndicator indicator, const std::string& defaultFileName) {
	rest.erase(0, rest.find_first_not_of(" \t\n\r\f\v"));
	if (rest.empty()) {
		throw SyntaxError("truncate: missing filename");
	}
	return new Truncate(rest);
}