#pragma once
#include "Command.h"
#include "Writer.h"
#include <string>
class Head : public Command {
public:
	Head(int count, std::string text, Writer* stream) : count(count), text(text), stream(stream) {};
	~Head() override { delete stream; }
	void setInput(const std::string& input) override { text = input; }
	void setWriter(Writer* w) override { delete stream; stream = w; }
	virtual void execute() override;
	inline virtual bool canBeInPipe() { return true; }
	inline virtual std::string getName() { return "head"; }
private:
	int count;
	std::string text;
	Writer* stream;
};