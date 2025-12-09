#include "Piece.hpp"
#include "Board.hpp"
#include "PieceFactory.hpp"
#include <cmath>

namespace chess
{

Piece::Piece(Color color, PieceType type)
    : m_color(color)
    , m_type(type)
{
}

bool Piece::canAttack(const Board& board, const Position& from, const Position& to) const
{
    return canMove(board, from, to);
}

Pawn::Pawn(Color color)
    : Piece(color, PieceType::Pawn)
{
}

bool Pawn::canMove(const Board& board, const Position& from, const Position& to) const
{
    int direction = (m_color == Color::White) ? -1 : 1;
    int startRow = (m_color == Color::White) ? 6 : 1;
    int dr = to.row - from.row;
    int dc = std::abs(to.col - from.col);

    // forward one
    if (dc == 0 && dr == direction && board.isEmpty(to))
        return true;

    // forward two from start
    if (dc == 0 && dr == 2 * direction && from.row == startRow && !hasMoved())
    {
        Position between{ from.row + direction, from.col };
        return board.isEmpty(to) && board.isEmpty(between);
    }

    // capture
    if (dc == 1 && dr == direction)
    {
        const Piece* target = board.getPiece(to);
        if (target && target->color() != m_color) return true;
        auto ep = board.enPassantTarget();
        if (ep && *ep == to) return true;
    }

    return false;
}

bool Pawn::canAttack(const Board&, const Position& from, const Position& to) const
{
    int direction = (m_color == Color::White) ? -1 : 1;
    int dr = to.row - from.row;
    int dc = std::abs(to.col - from.col);
    return dc == 1 && dr == direction;
}

std::unique_ptr<Piece> Pawn::clone() const
{
    auto p = std::make_unique<Pawn>(m_color);
    p->m_hasMoved = m_hasMoved;
    return p;
}

Rook::Rook(Color color)
    : Piece(color, PieceType::Rook)
{
}

bool Rook::canMove(const Board& board, const Position& from, const Position& to) const
{
    if (from.row != to.row && from.col != to.col) return false;
    return board.isPathClear(from, to);
}

std::unique_ptr<Piece> Rook::clone() const
{
    auto p = std::make_unique<Rook>(m_color);
    p->m_hasMoved = m_hasMoved;
    return p;
}

Knight::Knight(Color color)
    : Piece(color, PieceType::Knight)
{
}

bool Knight::canMove(const Board&, const Position& from, const Position& to) const
{
    int dr = std::abs(to.row - from.row);
    int dc = std::abs(to.col - from.col);
    return (dr == 2 && dc == 1) || (dr == 1 && dc == 2);
}

std::unique_ptr<Piece> Knight::clone() const
{
    auto p = std::make_unique<Knight>(m_color);
    p->m_hasMoved = m_hasMoved;
    return p;
}

Bishop::Bishop(Color color)
    : Piece(color, PieceType::Bishop)
{
}

bool Bishop::canMove(const Board& board, const Position& from, const Position& to) const
{
    if (std::abs(to.row - from.row) != std::abs(to.col - from.col)) return false;
    return board.isPathClear(from, to);
}

std::unique_ptr<Piece> Bishop::clone() const
{
    auto p = std::make_unique<Bishop>(m_color);
    p->m_hasMoved = m_hasMoved;
    return p;
}

Queen::Queen(Color color)
    : Piece(color, PieceType::Queen)
{
}

bool Queen::canMove(const Board& board, const Position& from, const Position& to) const
{
    if (from.row == to.row || from.col == to.col)
        return board.isPathClear(from, to);

    if (std::abs(to.row - from.row) == std::abs(to.col - from.col))
        return board.isPathClear(from, to);

    return false;
}

std::unique_ptr<Piece> Queen::clone() const
{
    auto p = std::make_unique<Queen>(m_color);
    p->m_hasMoved = m_hasMoved;
    return p;
}

King::King(Color color)
    : Piece(color, PieceType::King)
{
}

bool King::canMove(const Board&, const Position& from, const Position& to) const
{
    int dr = std::abs(to.row - from.row);
    int dc = std::abs(to.col - from.col);
    return dr <= 1 && dc <= 1 && !(dr == 0 && dc == 0);
}

std::unique_ptr<Piece> King::clone() const
{
    auto p = std::make_unique<King>(m_color);
    p->m_hasMoved = m_hasMoved;
    return p;
}

std::unique_ptr<Piece> createPiece(PieceType type, Color color)
{
    return PieceFactory::instance().create(type, color);
}

} // namespace chess

