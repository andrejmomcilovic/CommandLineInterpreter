#include "BatchFactory.h"
#include "RedirectParser.h"
#include "SyntaxError.h"
Command* BatchFactory::create(std::string rest, CommandIndicator indicator, const std::string& defaultFileName) {
	rest.erase(0, rest.find_first_not_of(" \t\n\r\f\v"));
	if (rest.empty()) {
		throw SyntaxError("batch: missing filename");
	}
	size_t pos = rest.find_first_of(" \t\n\r\f\v");
	if (pos == std::string::npos) return new Batch(rest);
	std::string other = rest.substr(pos, rest.size());
	rest = rest.substr(0, pos);
	other.erase(0, other.find_first_not_of(" \t\n\r\f\v"));
	if (other[0] == '>' && other[1] == '>') return new Batch(rest, other.substr(2, other.size()), true);
	if (other[0] == '>') return new Batch(rest, other.substr(1, other.size()));
	return new Batch(rest);
}