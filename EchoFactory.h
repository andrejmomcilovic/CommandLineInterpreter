#pragma once
#include "CommandFactory.h"
#include "Echo.h"
class EchoFactory : public CommandFactory {
public: 
	 Command* create(std::string rest, CommandIndicator indicator, const std::string& defaultFileName) override;
};