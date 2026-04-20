#include <iostream>
#include "Parser.h"
#include "Command.h"
#include "Reader.h"
#include "ConsoleReader.h"
#include "UnknownCommand.h"
#include "PipeException.h"
#include "LexicalException.h"
#include "SyntaxError.h"
#include "SemanticException.h"
#include "FileException.h"
#include "ExecutionException.h"
#include "Symbol.h"

using namespace std;

int main() {
	Reader* r = new ConsoleReader();
	while (true) {
		try {
			Symbol::getInstance()->execute();
			Command* c = Parser::getInstance().Parse(r->readLine());
			c->execute();
			delete c;
		}
		catch (const LexicalException& e) {
			cout << e.what() << endl;
		}
		catch (const UnknownCommand& e) {
			cout << e.what() << endl;
		}
		catch (const SyntaxError& e) {
			cout << e.what() << endl;
		}
		catch (const SemanticException& e) {
			cout << e.what() << endl;
		}
		catch (const PipeException& e) {
			cout << e.what() << endl;
		}
		catch (const FileException& e) {
			cout << e.what() << endl;
		}
		catch (const ExecutionException& e) {
			cout << e.what() << endl;
		}
		catch (const std::exception& e) {
			cout << e.what() << endl;
		}
	}
	delete r;
	return 0;
}