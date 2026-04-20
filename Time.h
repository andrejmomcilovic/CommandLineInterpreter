#pragma once
#include "Command.h"
#include "Writer.h"
#include "ConsoleWriter.h"
#include "FileWriter.h"
class Time : public Command
{
public:
	Time(Writer* stream) : stream(stream) {};
	~Time() override { delete stream; }
	void setWriter(Writer* w) override { delete stream; stream = w; }
	virtual void execute() override;
	inline virtual bool canBeInPipe() { return false; }
	inline virtual std::string getName() { return "time"; }
private:
	Writer* stream;
};

