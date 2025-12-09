#include "MoveValidator.hpp"
#include <sstream>
#include <cmath>
#include <optional>

namespace chess
{

namespace
{
    bool isCastlingAttempt(const Move& move, const Piece* piece)
    {
        if (!piece || piece->type() != PieceType::King) return false;
        return std::abs(move.to.col - move.from.col) == 2 && move.from.row == move.to.row;
    }

    bool isEnPassantAttempt(const Board& board, const Move& move, const Piece* piece)
    {
        if (!piece || piece->type() != PieceType::Pawn) return false;
        auto ep = board.enPassantTarget();
        if (!ep || *ep != move.to) return false;
        int dr = move.to.row - move.from.row;
        int dc = std::abs(move.to.col - move.from.col);
        int direction = (piece->color() == Color::White) ? -1 : 1;
        return dc == 1 && dr == direction && board.getPiece(move.to) == nullptr;
    }

    bool isPromotionSquare(const Piece* piece, const Position& to)
    {
        if (!piece || piece->type() != PieceType::Pawn) return false;
        return (piece->color() == Color::White && to.row == 0) ||
               (piece->color() == Color::Black && to.row == Board::SIZE - 1);
    }

    bool canCastle(const Board& board, const Move& move, const Piece* king, const MoveValidator& validator)
    {
        if (!king || king->type() != PieceType::King) return false;
        if (king->hasMoved()) return false;
        if (move.from.row != move.to.row) return false;
        int row = move.from.row;
        int dc = move.to.col - move.from.col;
        if (std::abs(dc) != 2) return false;

        bool kingSide = dc > 0;
        Position rookPos{ row, kingSide ? Board::SIZE - 1 : 0 };
        const Piece* rook = board.getPiece(rookPos);
        if (!rook || rook->type() != PieceType::Rook || rook->color() != king->color() || rook->hasMoved()) return false;

        Position step1{ row, kingSide ? 5 : 3 };
        Position step2{ row, kingSide ? 6 : 2 };
        if (!board.isEmpty(step1) || !board.isEmpty(step2)) return false;
        if (!kingSide)
        {
            Position between{ row, 1 };
            if (!board.isEmpty(between)) return false;
        }

        Color enemy = Board::opposite(king->color());
        if (validator.isSquareAttacked(board, move.from, enemy)) return false;
        if (validator.isSquareAttacked(board, step1, enemy)) return false;
        if (validator.isSquareAttacked(board, step2, enemy)) return false;

        return true;
    }
}

bool MoveValidator::isLegalMove(const Board& board, const Move& move) const
{
    if (!board.inBounds(move.from) || !board.inBounds(move.to)) return false;
    if (move.from == move.to) return false;

    const Piece* moving = board.getPiece(move.from);
    if (!moving) return false;

    const Piece* target = board.getPiece(move.to);
    if (target && target->color() == moving->color()) return false;

    bool castling = isCastlingAttempt(move, moving) && canCastle(board, move, moving, *this);
    bool enPassant = isEnPassantAttempt(board, move, moving);
    bool normal = moving->canMove(board, move.from, move.to);
    if (!(castling || enPassant || normal)) return false;

    Board simulation(board);
    applyMove(simulation, move);

    Position kingPos = simulation.findKing(moving->color());
    if (kingPos.row < 0) return false;

    return !isSquareAttacked(simulation, kingPos, Board::opposite(moving->color()));
}

bool MoveValidator::isSquareAttacked(const Board& board, const Position& square, Color attacker) const
{
    if (!board.inBounds(square)) return false;

    for (int r = 0; r < Board::SIZE; ++r)
    {
        for (int c = 0; c < Board::SIZE; ++c)
        {
            Position from{ r, c };
            const Piece* piece = board.getPiece(from);
            if (!piece || piece->color() != attacker) continue;

            if (piece->canAttack(board, from, square))
            {
                const Piece* occupant = board.getPiece(square);
                if (!occupant || occupant->color() != attacker)
                    return true;
            }
        }
    }
    return false;
}

bool MoveValidator::hasLegalMoves(const Board& board, Color color) const
{
    for (int r = 0; r < Board::SIZE; ++r)
    {
        for (int c = 0; c < Board::SIZE; ++c)
        {
            Position from{ r, c };
            const Piece* piece = board.getPiece(from);
            if (!piece || piece->color() != color) continue;

            for (int tr = 0; tr < Board::SIZE; ++tr)
            {
                for (int tc = 0; tc < Board::SIZE; ++tc)
                {
                    Move move{ from, Position{ tr, tc }, std::nullopt };
                    if (isLegalMove(board, move))
                        return true;
                }
            }
        }
    }
    return false;
}

std::string MoveValidator::moveToUCI(const Move& move) const
{
    auto toFile = [](int col) { return static_cast<char>('a' + col); };
    auto toRank = [](int row) { return static_cast<char>('1' + (Board::SIZE - 1 - row)); };

    std::ostringstream oss;
    oss << toFile(move.from.col) << toRank(move.from.row)
        << toFile(move.to.col) << toRank(move.to.row);
    if (move.promotion)
    {
        char promo = 'q';
        switch (*move.promotion)
        {
        case PieceType::Rook: promo = 'r'; break;
        case PieceType::Bishop: promo = 'b'; break;
        case PieceType::Knight: promo = 'n'; break;
        default: break;
        }
        oss << promo;
    }
    return oss.str();
}

void MoveValidator::applyMove(Board& board, const Move& move) const
{
    const Piece* moving = board.getPiece(move.from);
    if (!moving) return;

    bool enPassant = isEnPassantAttempt(board, move, moving);
    bool castling = isCastlingAttempt(move, moving) && canCastle(board, move, moving, *this);

    board.clearEnPassantTarget();

    if (castling)
    {
        bool kingSide = move.to.col > move.from.col;
        Position rookFrom{ move.from.row, kingSide ? Board::SIZE - 1 : 0 };
        Position rookTo{ move.from.row, kingSide ? 5 : 3 };
        board.movePiece(move.from, move.to);
        board.movePiece(rookFrom, rookTo);
        return;
    }

    if (enPassant)
    {
        int capRow = moving->color() == Color::White ? move.to.row + 1 : move.to.row - 1;
        board.takePiece({ capRow, move.to.col });
    }
    else
    {
        board.takePiece(move.to); // normal capture
    }

    // set en passant target if double pawn push
    if (moving->type() == PieceType::Pawn && std::abs(move.to.row - move.from.row) == 2)
    {
        int dir = (moving->color() == Color::White) ? -1 : 1;
        board.setEnPassantTarget(Position{ move.from.row + dir, move.from.col });
    }

    board.movePiece(move.from, move.to);

    if (moving->type() == PieceType::Pawn && isPromotionSquare(moving, move.to))
    {
        PieceType promo = move.promotion.value_or(PieceType::Queen);
        board.placePiece(move.to, createPiece(promo, moving->color()));
    }
}

} // namespace chess

