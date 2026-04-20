#include "Head.h"
void Head::execute() {
	int counter = 0;
	for (int i = 0; i < text.size() && counter < count; i++) {
		if (text[i] == '\n') counter++;
		*stream << text[i];
	}
}