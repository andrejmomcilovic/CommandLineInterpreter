#pragma once
#include <string>

//Klasa zaduzena za leksicku analizu komandne linije
//Proverava da li postoje nedozvoljeni znakovi van navodnika
//i baca LexicalError izuzetak sa pozicijama tih znakova
class LexicalAnalyzer {
public:
	//Proverava komandnu liniju i baca LexicalError ako postoje nedozvoljeni znakovi
	static void check(const std::string& input);

private:
	//Proverava da li je karakter dozvoljen van navodnika
	static bool isAllowedOutsideQuotes(char c);
};
