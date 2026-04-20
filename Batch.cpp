#include "Batch.h"
#include "Parser.h"
#include "Reader.h"
#include "FileReader.h"
#include "UnknownCommand.h"
#include <iostream>

void Batch::execute() {
	Reader* f = new FileReader(FileName);
	while (!f->isEOF()) {
		try {
			std::string line = f->readLine();
			if (line.empty()) continue;
			Command* c = Parser::getInstance().Parse(line, regularCommand, outputFile);   //pristup Parser - u iz Batcha
			c->execute();
			delete c;
		}
		catch (const std::exception& e) {
			std::cerr << e.what() << std::endl;
		}
	}
	delete f;
}