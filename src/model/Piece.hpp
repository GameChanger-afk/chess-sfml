#pragma once

#include <memory>

namespace chess
{

struct Position
{
    int row = 0;
    int col = 0;

    bool operator==(const Position& other) const { return row == other.row && col == other.col; }
    bool operator!=(const Position& other) const { return !(*this == other); }
};

enum class Color
{
    White,
    Black
};

enum class PieceType
{
    None,
    Pawn,
    Rook,
    Knight,
    Bishop,
    Queen,
    King
};

class Board;

class Piece
{
public:
    Piece(Color color, PieceType type);
    virtual ~Piece() = default;

    Color color() const { return m_color; }
    PieceType type() const { return m_type; }

    bool hasMoved() const { return m_hasMoved; }
    void markMoved() { m_hasMoved = true; }

    virtual bool canMove(const Board& board, const Position& from, const Position& to) const = 0;
    virtual bool canAttack(const Board& board, const Position& from, const Position& to) const;
    virtual std::unique_ptr<Piece> clone() const = 0;

protected:
    Color m_color;
    PieceType m_type;
    bool m_hasMoved = false;
};

class Pawn : public Piece
{
public:
    explicit Pawn(Color color);
    bool canMove(const Board& board, const Position& from, const Position& to) const override;
    bool canAttack(const Board& board, const Position& from, const Position& to) const override;
    std::unique_ptr<Piece> clone() const override;
};

class Rook : public Piece
{
public:
    explicit Rook(Color color);
    bool canMove(const Board& board, const Position& from, const Position& to) const override;
    std::unique_ptr<Piece> clone() const override;
};

class Knight : public Piece
{
public:
    explicit Knight(Color color);
    bool canMove(const Board& board, const Position& from, const Position& to) const override;
    std::unique_ptr<Piece> clone() const override;
};

class Bishop : public Piece
{
public:
    explicit Bishop(Color color);
    bool canMove(const Board& board, const Position& from, const Position& to) const override;
    std::unique_ptr<Piece> clone() const override;
};

class Queen : public Piece
{
public:
    explicit Queen(Color color);
    bool canMove(const Board& board, const Position& from, const Position& to) const override;
    std::unique_ptr<Piece> clone() const override;
};

class King : public Piece
{
public:
    explicit King(Color color);
    bool canMove(const Board& board, const Position& from, const Position& to) const override;
    std::unique_ptr<Piece> clone() const override;
};

std::unique_ptr<Piece> createPiece(PieceType type, Color color);

} // namespace chess

