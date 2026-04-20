#pragma once
#include "Command.h"
#include <string>
class Rm : public Command {
public:
	Rm(std::string FileName) : FileName(FileName) {};
	virtual void execute() override;
	inline virtual bool canBeInPipe() { return false; }
	inline virtual std::string getName() { return "rm"; }
private:
	std::string FileName;
};