#pragma once
#include "Command.h"
#include <string>
#include "Symbol.h" //ovo zelimo da izmenjamo
class Prompt : public Command {
public:
	Prompt(std::string output) : output(output) {};
	virtual void execute() override;
	inline virtual bool canBeInPipe() { return false; }
	inline virtual std::string getName() { return "prompt"; }
private:
	std::string output;
};