#pragma once
#include "Reader.h"
#include <fstream>
class FileReader : public Reader
{
public:
	FileReader(std::string fileName);

	~FileReader();
private:
	std::string fileName;
};

