#include "PieceFactory.hpp"

namespace chess
{

PieceFactory::PieceFactory()
{
    auto reg = [this](PieceType type, Color color, auto maker)
    {
        m_factory.registerCreator(PieceKey{ type, color }, [maker, color]() { return maker(color); });
    };

    auto pawn   = [](Color c) { return new Pawn(c); };
    auto rook   = [](Color c) { return new Rook(c); };
    auto knight = [](Color c) { return new Knight(c); };
    auto bishop = [](Color c) { return new Bishop(c); };
    auto queen  = [](Color c) { return new Queen(c); };
    auto king   = [](Color c) { return new King(c); };

    for (Color c : { Color::White, Color::Black })
    {
        reg(PieceType::Pawn,   c, pawn);
        reg(PieceType::Rook,   c, rook);
        reg(PieceType::Knight, c, knight);
        reg(PieceType::Bishop, c, bishop);
        reg(PieceType::Queen,  c, queen);
        reg(PieceType::King,   c, king);
    }
}

PieceFactory& PieceFactory::instance()
{
    static PieceFactory factory;
    return factory;
}

std::unique_ptr<Piece> PieceFactory::create(PieceType type, Color color) const
{
    return m_factory.create(PieceKey{ type, color });
}

} // namespace chess

