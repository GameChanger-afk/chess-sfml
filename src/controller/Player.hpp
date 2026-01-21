#pragma once

#include <memory>
#include <optional>
#include <vector>
#include <string>
#include "model/Piece.hpp"
#include "controller/MoveValidator.hpp"

namespace chess
{

class Player
{
public:
    explicit Player(Color color) : m_color(color) {}
    virtual ~Player() = default;

    Color color() const { return m_color; }
    virtual bool isHuman() const = 0;

private:
    Color m_color;
};

class HumanPlayer : public Player
{
public:
    explicit HumanPlayer(Color color) : Player(color) {}
    bool isHuman() const override { return true; }
};

class AIPlayer : public Player
{
public:
    AIPlayer(Color color, std::shared_ptr<class AIEngine> engine);

    bool isHuman() const override { return false; }
    std::shared_ptr<class AIEngine> engine() const { return m_engine; }

    std::optional<Move> requestMove(const Board& board, const MoveValidator& validator, const std::vector<std::string>& history);

private:
    std::shared_ptr<class AIEngine> m_engine;
};

} // namespace chess

