#pragma once
#include "CommandFactory.h"
#include "Touch.h"
class TouchFactory : public CommandFactory {
public:
	Command* create(std::string rest, CommandIndicator indicator, const std::string& defaultFileName) override;
};