#pragma once
#include "CommandFactory.h"
#include "Batch.h"
class BatchFactory : public CommandFactory {
public:
	Command* create(std::string rest, CommandIndicator indicator, const std::string& defaultFileName) override;
};
