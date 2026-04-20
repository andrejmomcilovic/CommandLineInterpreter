#include "Rm.h"
#include "ExecutionException.h"
#include <filesystem>
namespace fs = std::filesystem;
void Rm::execute() {
	if (!fs::exists(FileName)) {
		throw ExecutionException("rm", "file " + FileName + " does not exist");
	}
	if (!fs::remove(FileName)) {
		throw ExecutionException("rm", "cannot remove file " + FileName);
	}
}