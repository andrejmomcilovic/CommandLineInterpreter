#include "Truncate.h"
#include "ExecutionException.h"
#include <fstream>
#include <filesystem>
void Truncate::execute() {
	if (!std::filesystem::exists(FileName)) {
		throw ExecutionException("truncate", "file " + FileName + " does not exist");
	}
	std::ofstream file(FileName, std::ios::trunc);
	if (!file.is_open()) {
		throw ExecutionException("truncate", "cannot open file " + FileName);
	}
	file.close();
}