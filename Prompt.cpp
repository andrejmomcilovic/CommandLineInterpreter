#include "Prompt.h"
void Prompt::execute() {
	Symbol::getInstance()->changeSymbol(this->output);
}