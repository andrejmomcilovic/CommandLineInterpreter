#include "LexicalAnalyzer.h"
#include "LexicalException.h"
#include <vector>
#include <cctype>

bool LexicalAnalyzer::isAllowedOutsideQuotes(char c) {
	if (std::isalnum((unsigned char)c)) return true;
	if (c == ' ' || c == '\t') return true;
	if (c == '"' || c == '|' || c == '<' || c == '>') return true;
	if (c == '-' || c == '.' || c == '_') return true;
	if (c == '/' || c == '\\' || c == ':') return true;
	return false;
}

void LexicalAnalyzer::check(const std::string& input) {
	std::vector<int> badPositions;
	bool inQuotes = false;

	for (int i = 0; i < (int)input.size(); i++) {
		if (input[i] == '"') {
			inQuotes = !inQuotes;
			continue;
		}
		if (!inQuotes && !isAllowedOutsideQuotes(input[i])) {
			badPositions.push_back(i);
		}
	}

	if (!badPositions.empty()) {
		throw LexicalException(input, badPositions);
	}
}
