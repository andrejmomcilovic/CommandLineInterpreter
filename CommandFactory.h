#pragma once

#include <string>

class Command;  //deklaracija unapred, zelimo izbeci kruznu zavisnost

class Writer;

enum CommandIndicator { regularCommand, firstInPipe, inPipe, lastInPipe };


static bool shouldReadInput(CommandIndicator ind) {
	return (ind == regularCommand || ind == firstInPipe);
}


static bool shouldWriteOutput(CommandIndicator ind) {
	return (ind == regularCommand || ind == lastInPipe);
}


class CommandFactory {
public:
	virtual ~CommandFactory() = default;
	Writer* createWriter(std::string& rest, CommandIndicator ind, const std::string& defaultOutputFile);

	//Kreira komandu na osnovu ostatka komandne linije
	virtual Command* create(std::string rest, CommandIndicator indicator, const std::string& defaultFileName) = 0;
};