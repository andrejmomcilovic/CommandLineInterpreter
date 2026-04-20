#pragma once
#include "Command.h"
#include <vector>
#include <string>
class PipeCommand : public Command {
public:
	PipeCommand(std::vector<std::string> strCommands) : strCommands(strCommands) {};
	virtual void execute() override;
	inline virtual bool canBeInPipe() { return false; }
	inline virtual std::string getName() { return "pipe command"; }
private:
	std::vector<std::string> strCommands;
};