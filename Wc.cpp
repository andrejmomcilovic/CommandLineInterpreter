#include "Wc.h"
#include "SyntaxError.h"
#include <sstream>
#include <cstring>
void Wc::execute() {
	if (this->option != "-w" && this->option != "-c") {
		throw SyntaxError("wc: unknown option " + this->option + " (expected -w or -c)");
	}
	if (this->option == "-w") {
		std::stringstream ss(argument);
		std::string contain;
		int count = 0;
		while (ss >> contain) {
			count++;
		}
		*stream << count << '\n';
	}
	if (this->option == "-c") {
		*stream << strlen(argument.c_str()) << '\n';
	}
}