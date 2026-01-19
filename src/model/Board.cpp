#include "Board.hpp"
#include <algorithm>
#include <cmath>

namespace chess
{

namespace
{
    bool positionsAligned(const Position& a, const Position& b)
    {
        return a.row == b.row || a.col == b.col || std::abs(a.row - b.row) == std::abs(a.col - b.col);
    }
}

Board::Board()
{
    reset();
}

Board::Board(const Board& other)
{
    m_enPassantTarget = other.m_enPassantTarget;
    for (int r = 0; r < SIZE; ++r)
    {
        for (int c = 0; c < SIZE; ++c)
        {
            const auto& src = other.m_grid[r][c];
            if (src)
            {
                m_grid[r][c] = src->clone();
            }
        }
    }
}

Board& Board::operator=(const Board& other)
{
    if (this == &other) return *this;
    Board tmp(other);
    m_grid.swap(tmp.m_grid);
    m_enPassantTarget.swap(tmp.m_enPassantTarget);
    return *this;
}

void Board::reset()
{
    for (auto& row : m_grid)
    {
        for (auto& cell : row)
        {
            cell.reset();
        }
    }
    m_enPassantTarget.reset();

    m_grid[0][0] = std::make_unique<Rook>(Color::Black);
    m_grid[0][1] = std::make_unique<Knight>(Color::Black);
    m_grid[0][2] = std::make_unique<Bishop>(Color::Black);
    m_grid[0][3] = std::make_unique<Queen>(Color::Black);
    m_grid[0][4] = std::make_unique<King>(Color::Black);
    m_grid[0][5] = std::make_unique<Bishop>(Color::Black);
    m_grid[0][6] = std::make_unique<Knight>(Color::Black);
    m_grid[0][7] = std::make_unique<Rook>(Color::Black);
    for (int c = 0; c < SIZE; ++c)
    {
        m_grid[1][c] = std::make_unique<Pawn>(Color::Black);
    }

    for (int c = 0; c < SIZE; ++c)
    {
        m_grid[6][c] = std::make_unique<Pawn>(Color::White);
    }
    m_grid[7][0] = std::make_unique<Rook>(Color::White);
    m_grid[7][1] = std::make_unique<Knight>(Color::White);
    m_grid[7][2] = std::make_unique<Bishop>(Color::White);
    m_grid[7][3] = std::make_unique<Queen>(Color::White);
    m_grid[7][4] = std::make_unique<King>(Color::White);
    m_grid[7][5] = std::make_unique<Bishop>(Color::White);
    m_grid[7][6] = std::make_unique<Knight>(Color::White);
    m_grid[7][7] = std::make_unique<Rook>(Color::White);
}

bool Board::inBounds(const Position& pos) const
{
    return pos.row >= 0 && pos.row < SIZE && pos.col >= 0 && pos.col < SIZE;
}

bool Board::isEmpty(const Position& pos) const
{
    return inBounds(pos) && !m_grid[pos.row][pos.col];
}

const Piece* Board::getPiece(const Position& pos) const
{
    if (!inBounds(pos)) return nullptr;
    return m_grid[pos.row][pos.col].get();
}

Piece* Board::getPiece(const Position& pos)
{
    if (!inBounds(pos)) return nullptr;
    return m_grid[pos.row][pos.col].get();
}

void Board::placePiece(const Position& pos, std::unique_ptr<Piece> piece)
{
    if (!inBounds(pos)) return;
    m_grid[pos.row][pos.col] = std::move(piece);
}

std::unique_ptr<Piece> Board::takePiece(const Position& pos)
{
    if (!inBounds(pos)) return nullptr;
    auto taken = std::move(m_grid[pos.row][pos.col]);
    m_grid[pos.row][pos.col].reset();
    return taken;
}

void Board::movePiece(const Position& from, const Position& to)
{
    if (!inBounds(from) || !inBounds(to)) return;
    auto piece = takePiece(from);
    if (piece)
    {
        piece->markMoved();
        placePiece(to, std::move(piece));
    }
}

bool Board::isPathClear(const Position& from, const Position& to) const
{
    if (!positionsAligned(from, to)) return false;

    int dr = (to.row > from.row) ? 1 : (to.row < from.row ? -1 : 0);
    int dc = (to.col > from.col) ? 1 : (to.col < from.col ? -1 : 0);

    Position current{ from.row + dr, from.col + dc };
    while (current != to)
    {
        if (!isEmpty(current)) return false;
        current.row += dr;
        current.col += dc;
    }
    return true;
}

Position Board::findKing(Color color) const
{
    auto& cached = (color == Color::White) ? m_whiteKingPos : m_blackKingPos;
    if (cached) return *cached;
    
    // Иначе ищем
    for (int r = 0; r < SIZE; ++r)
    {
        for (int c = 0; c < SIZE; ++c)
        {
            const Piece* piece = m_grid[r][c].get();
            if (piece && piece->type() == PieceType::King && piece->color() == color)
            {
                Position pos{r, c};
                cached = pos;  
                return pos;
            }
        }
    }
    return Position{-1, -1};
}

void Board::updateKingPosition(Color color, const Position& pos)
{
    if (color == Color::White) m_whiteKingPos = pos;
    else m_blackKingPos = pos;
}

} // namespace chess

