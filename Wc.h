#pragma once
#include "Command.h"
#include <string>
#include "Writer.h"
#include "ConsoleWriter.h"
#include "FileWriter.h"
class Wc : public Command
{
public:
	Wc(std::string option, std::string argument, Writer* stream) : option(option), argument(argument), stream(stream) {};
	~Wc() override { delete stream; }
	void setInput(const std::string& input) override { argument = input; }
	void setWriter(Writer* w) override { delete stream; stream = w; }
	virtual void execute() override;
	inline virtual bool canBeInPipe() { return true; }
	inline virtual std::string getName() { return "wc"; }
private:
	std::string option;
	std::string argument;
	Writer* stream;
};

