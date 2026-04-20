#include "FileReader.h"
#include "FileException.h"
FileReader::FileReader(std::string fileName) {
	this->fileName = fileName;
	m_inputStream = new std::ifstream(fileName);
	if (!((std::ifstream*)m_inputStream)->is_open()) {
		delete m_inputStream;
		m_inputStream = nullptr;
		throw FileException(fileName, "file does not exist or cannot be opened");
	}
}
FileReader :: ~FileReader() {
	std::ifstream* fileStream = (std::ifstream*)m_inputStream;
	fileStream->close();
}