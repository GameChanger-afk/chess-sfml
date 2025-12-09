#pragma once

#include <optional>
#include <string>
#include "../model/Board.hpp"

namespace chess
{

struct Move
{
    Position from;
    Position to;
    std::optional<PieceType> promotion;
};

class MoveValidator
{
public:
    bool isLegalMove(const Board& board, const Move& move) const;
    bool isSquareAttacked(const Board& board, const Position& square, Color attacker) const;
    bool hasLegalMoves(const Board& board, Color color) const;

    std::string moveToUCI(const Move& move) const;
    void applyMove(Board& board, const Move& move) const;
};

} // namespace chess

