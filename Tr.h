#pragma once
#include "Command.h"
#include "Writer.h"
#include <string>
class Tr : public Command {
public:
	Tr(std::string text, std::string what, std::string with, Writer* stream) : text(text), what(what), with(with), stream(stream) {};
	~Tr() override { delete stream; }
	void setInput(const std::string& input) override { text = input; }
	void setWriter(Writer* w) override { delete stream; stream = w; }
	virtual void execute() override;
	inline virtual bool canBeInPipe() { return true; }
	inline virtual std::string getName() { return "tr"; }
private:
	std::string text, what, with;
	Writer* stream;
};