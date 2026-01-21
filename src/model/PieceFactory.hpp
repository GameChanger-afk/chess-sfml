#pragma once

#include <functional>
#include <memory>
#include "Piece.hpp"
#include "Factory.hpp"

namespace chess
{

struct PieceKey
{
    PieceType type;
    Color color;

    bool operator<(const PieceKey& other) const
    {
        if (type != other.type) return static_cast<int>(type) < static_cast<int>(other.type);
        return static_cast<int>(color) < static_cast<int>(other.color);
    }
};

// Фабрика фигур на основе обобщённой Factory:
// IdentifierType = PieceKey (тип + цвет), Creator = Piece*().
class PieceFactory
{
public:
    static PieceFactory& instance();

    std::unique_ptr<Piece> create(PieceType type, Color color) const;

private:
    PieceFactory();

    using Creator = std::function<Piece*()>;
    Factory<Piece, PieceKey, Creator> m_factory;
};

} // namespace chess

