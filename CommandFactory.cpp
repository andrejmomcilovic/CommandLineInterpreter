#include "CommandFactory.h"
#include "RedirectParser.h"
#include "ConsoleWriter.h"

Writer* CommandFactory :: createWriter(std::string& rest, CommandIndicator ind, const std::string& defaultOutputFile) {
	if (shouldWriteOutput(ind))
		return RedirectParser::OutputRedirecter(rest, defaultOutputFile);
	return new ConsoleWriter();
}