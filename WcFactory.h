#pragma once
#include "CommandFactory.h"
#include "Wc.h"
class WcFactory : public CommandFactory {
public:
	Command* create(std::string rest, CommandIndicator indicator, const std::string& defaultFileName) override;
};