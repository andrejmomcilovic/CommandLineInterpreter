#include "Touch.h"
#include "ExecutionException.h"
#include <fstream>
#include <iostream>
void Touch::execute() {
	std::ifstream f(filename);
	if (f.good()) {
		f.close();
		throw ExecutionException("touch", "file " + filename + " already exists");
	}
	else {
		std::ofstream f(filename);
		if (!f.is_open()) {
			throw ExecutionException("touch", "cannot create file " + filename);
		}
		f.close();
	}
}
