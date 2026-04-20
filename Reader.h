#pragma once

#include <string>
#include <istream>

class Reader {
public:
	std::string readLine();

	bool isEOF();

	virtual ~Reader();

protected:
	Reader();

protected:
	std::istream* m_inputStream;
};