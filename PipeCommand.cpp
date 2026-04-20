#include "PipeCommand.h"
#include "Parser.h"
#include "StringWriter.h"
#include "PipeException.h"

void PipeCommand::execute() {
	std::string pipeData;

	for (int i = 0; i < strCommands.size(); i++) {
		CommandIndicator ind;
		if (i == 0) ind = firstInPipe;
		else if (i == strCommands.size() - 1) ind = lastInPipe;
		else ind = inPipe;

		Command* c = Parser::getInstance().Parse(strCommands[i], ind);

		//za ne-prvu komandu, postavljamo ulazni tok iz prethodne komande
		if (i > 0) {
			std::string input = pipeData;
			if (!input.empty() && input.back() == '\n')
				input.pop_back();
			c->setInput(input);
		}

		//za ne-poslednju komandu, hvatamo izlaz u StringWriter
		if (i < strCommands.size() - 1) {
			if (!c->canBeInPipe()) {
				std::string name = c->getName();
				delete c;
				throw PipeException(name);
			}
			StringWriter* sw = new StringWriter();
			c->setWriter(sw);
			c->execute();
			pipeData = sw->getBuffer();
		}
		else {
			//poslednja komanda pise na svoj originalni Writer
			c->execute();
		}

		delete c;
	}
}
