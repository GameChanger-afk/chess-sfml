#pragma once

#include "Piece.hpp"
#include <array>
#include <memory>
#include <optional>

namespace chess
{

class Board
{
public:
    static constexpr int SIZE = 8;

    Board();
    Board(const Board& other);
    Board& operator=(const Board& other);

    void reset();

    bool inBounds(const Position& pos) const;
    bool isEmpty(const Position& pos) const;
    const Piece* getPiece(const Position& pos) const;
    Piece* getPiece(const Position& pos);

    void placePiece(const Position& pos, std::unique_ptr<Piece> piece);
    std::unique_ptr<Piece> takePiece(const Position& pos);
    void movePiece(const Position& from, const Position& to);

    bool isPathClear(const Position& from, const Position& to) const;
    Position findKing(Color color) const;

    static Color opposite(Color color) { return color == Color::White ? Color::Black : Color::White; }

    std::optional<Position> enPassantTarget() const { return m_enPassantTarget; }
    void setEnPassantTarget(std::optional<Position> target) { m_enPassantTarget = target; }
    void clearEnPassantTarget() { m_enPassantTarget.reset(); }

private:
    using Grid = std::array<std::array<std::unique_ptr<Piece>, SIZE>, SIZE>;
    Grid m_grid;
    std::optional<Position> m_enPassantTarget;

    mutable std::optional<Position> m_whiteKingPos;
    mutable std::optional<Position> m_blackKingPos;

    void updateKingPosition(Color color, const Position& pos);
};

} 

