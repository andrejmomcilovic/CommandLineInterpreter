#pragma once
#include "Command.h"
#include <string>
class Truncate : public Command {
public:
	Truncate(std::string FileName) : FileName(FileName) {};
	virtual void execute() override;
	inline virtual bool canBeInPipe() { return false; }
	inline virtual std::string getName() { return "truncate"; }
private:
	std::string FileName;
};

