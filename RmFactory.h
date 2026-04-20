#pragma once
#include "CommandFactory.h"
#include "Rm.h"
class RmFactory : public CommandFactory {
public:
	Command* create(std::string rest, CommandIndicator indicator, const std::string& defaultFileName) override;
};