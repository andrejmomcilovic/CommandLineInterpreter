#include "Tr.h"
void Tr::execute() {
	int pos = 0; //pocetna pozicija
	int tmp;
	while ((tmp = text.substr(pos, text.size()).find(what)) != std::string::npos) {
		text.replace(pos + tmp, what.size(), with);
		//zelimo da postavimo poziciju
		pos = tmp + 1;
	}
	*stream << text;
}