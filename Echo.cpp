#include "Echo.h"
void Echo::execute() {
	*stream << this->word;
}