#pragma once
#include "CommandFactory.h"
#include "Truncate.h"
class TruncateFactory : public CommandFactory {
public:
	Command* create(std::string rest, CommandIndicator indicator, const std::string& defaultFileName) override;
};