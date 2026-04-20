#pragma once
#include "CommandFactory.h"
#include "Tr.h"
class TrFactory : public CommandFactory {
public:
	Command* create(std::string rest, CommandIndicator indicator, const std::string& defaultFileName) override;
};
