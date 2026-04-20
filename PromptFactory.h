#pragma once
#include "CommandFactory.h"
#include "Prompt.h"
class PromptFactory : public CommandFactory {
public:
	Command* create(std::string rest, CommandIndicator indicator, const std::string& defaultFileName) override;
};