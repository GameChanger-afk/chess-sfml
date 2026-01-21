#pragma once

#include <string>
#include <vector>

namespace chess
{

class AIEngine
{
public:
    virtual ~AIEngine() = default;
    virtual void initialize() {}
    virtual std::string getBestMove(const std::vector<std::string>& history, int depth = 10) = 0;
};

} // namespace chess

