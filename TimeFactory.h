#pragma once
#include "CommandFactory.h"
#include "Time.h"
class TimeFactory : public CommandFactory {
public:
	Command* create(std::string rest, CommandIndicator indicator, const std::string& defaultFileName) override;
};