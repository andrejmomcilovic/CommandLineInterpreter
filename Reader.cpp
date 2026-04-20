#include "Reader.h"

std::string Reader::readLine() {
	std::string line;
	std::getline(*m_inputStream, line);
	if (!line.empty() && line.back() == '\r')
		line.pop_back();
	return line;
}

bool Reader::isEOF() {
	return m_inputStream->eof();
}

Reader::~Reader() {
}

Reader::Reader()
	: m_inputStream(nullptr)
{
}