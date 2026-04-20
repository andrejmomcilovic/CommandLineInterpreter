#pragma once
#include <string>

//forward declaration
class Writer;

//Klasa zaduzena za parsiranje redirekcija ulaznog i izlaznog toka
class RedirectParser {
public:
	//Cita sadrzaj fajla ili konzole i vraca ga kao string
	static std::string ReadFile(const std::string& fileName);

	//Parsira ulazni tok
	//Menja rest tako da ostane samo deo iza ulazne redirekcije
	static std::string InputRedirecter(std::string& rest);

	//Parsira izlazni tok: > ili >> redirekcija
	//Ako nema redirekcije vraca ConsoleWriter
	static Writer* OutputRedirecter(std::string& rest, const std::string& defaultOutputFIile);
};