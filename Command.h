#pragma once
#include <string>

class Writer;

class Command {
public:
	virtual void execute() = 0;
	//Postavlja ulazni tok komande (koristi se za cevovode)
	virtual void setInput(const std::string& input) {}
	//Postavlja izlazni tok komande (koristi se za cevovode)
	virtual void setWriter(Writer* w) {}
	inline virtual bool canBeInPipe() = 0;
	virtual ~Command() = default;
	inline virtual std::string getName() = 0;
};