#pragma once
#include "CommandFactory.h"
#include "Head.h"
class HeadFactory : public CommandFactory {
public:
	Command* create(std::string rest, CommandIndicator indicator, const std::string& defaultFileName) override;
};