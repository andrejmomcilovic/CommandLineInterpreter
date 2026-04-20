#pragma once
#include "CommandFactory.h"
#include "Date.h"
class DateFactory : public CommandFactory {
public:
	Command* create(std::string rest, CommandIndicator indicator, const std::string& defaultFileName) override;
};