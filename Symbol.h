#pragma once
#include <string>
//klasa u kojoj se nalazi simbol spremnosti naseg interpretera
//Singleton DP.
class Symbol {
public:
	static Symbol* getInstance();
	void execute();
	void changeSymbol(std::string newSymbol);
private:
	static Symbol* object;
	std::string readySymbol = "$";
	Symbol() {};
};