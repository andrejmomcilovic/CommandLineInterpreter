#pragma once
#include "Command.h"
#include <string>
#include "Writer.h"
class Echo : public Command
{
public:
	Echo(std::string word, Writer* stream) : word(word), stream(stream) {};
	~Echo() override { delete stream; }
	void setInput(const std::string& input) override { word = input; }
	void setWriter(Writer* w) override { delete stream; stream = w; }
	virtual void execute() override;
	inline virtual bool canBeInPipe() { return true; }
	inline virtual std::string getName() { return "echo"; }
private:
	std::string word;
	Writer* stream;
};

