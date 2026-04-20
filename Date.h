#pragma once
#include "Command.h"
#include "Writer.h"
#include "FileWriter.h"
#include "ConsoleWriter.h"
class Date : public Command
{
public:
	Date(Writer *stream) : stream(stream) {};
	~Date() override { delete stream; }
	void setWriter(Writer* w) override { delete stream; stream = w; }
	virtual void execute() override;
	inline virtual bool canBeInPipe() { return false; }
	inline virtual std::string getName() { return "date"; }
private:
	Writer* stream;
};

