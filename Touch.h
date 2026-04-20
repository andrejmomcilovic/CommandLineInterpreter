#pragma once
#include "Command.h"
#include <string>
class Touch : public Command
{
public:
	Touch(std::string filename) : filename(filename) {};
	virtual void execute() override;
	inline virtual bool canBeInPipe() { return false; }
	inline virtual std::string getName() { return "touch"; }
private:
	std::string filename;
};

