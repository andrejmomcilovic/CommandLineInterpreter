#include "Symbol.h"
#include <iostream>
Symbol* Symbol::object = nullptr;
Symbol* Symbol::getInstance() {
	if (!object) object = new Symbol();
	return object;
}
void Symbol::execute() {
	std::cout << readySymbol << " ";
}
void Symbol::changeSymbol(std::string newSymbol) {
	this->readySymbol = newSymbol;
}