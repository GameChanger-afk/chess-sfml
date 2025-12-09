#pragma once

#include "AIEngine.hpp"
#include <memory>
#include <vector>

namespace chess
{

class StockfishEngine : public AIEngine
{
public:
    explicit StockfishEngine(const std::string& enginePath);
    ~StockfishEngine();

    void initialize() override;
    std::string getBestMove(const std::vector<std::string>& history, int depth = 10) override;

private:
    struct Impl;
    std::unique_ptr<Impl> m_impl;
};

} // namespace chess

