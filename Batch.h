#pragma once
#include "Command.h"
#include <string>

class Batch : public Command {
public:
	Batch(std::string FileName, std::string outputFile = "", bool append = false) : FileName(FileName), outputFile(outputFile), append(append) {};
	virtual void execute() override;
	inline virtual bool canBeInPipe() { return false; }
	inline virtual std::string getName() { return "batch"; }
private:
	std::string FileName, outputFile;
	bool append;
};