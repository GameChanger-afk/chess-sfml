#include "Player.hpp"
#include "AIEngine.hpp"
#include <stdexcept>
#include <cctype>

namespace chess
{

AIPlayer::AIPlayer(Color color, std::shared_ptr<AIEngine> engine)
    : Player(color)
    , m_engine(std::move(engine))
{
    if (m_engine) m_engine->initialize();
}

namespace
{
    std::optional<Move> parseUCIMove(const std::string& uci)
    {
        if (uci.size() < 4) return std::nullopt;
        Move m{};
        m.from.col = uci[0] - 'a';
        m.from.row = Board::SIZE - 1 - (uci[1] - '1');
        m.to.col = uci[2] - 'a';
        m.to.row = Board::SIZE - 1 - (uci[3] - '1');
        if (uci.size() >= 5)
        {
            char p = static_cast<char>(std::tolower(uci[4]));
            switch (p)
            {
            case 'q': m.promotion = PieceType::Queen; break;
            case 'r': m.promotion = PieceType::Rook; break;
            case 'b': m.promotion = PieceType::Bishop; break;
            case 'n': m.promotion = PieceType::Knight; break;
            default: break;
            }
        }
        return m;
    }
}

std::optional<Move> AIPlayer::requestMove(const Board& board, const MoveValidator& validator, const std::vector<std::string>& history)
{
    if (!m_engine) return std::nullopt;

    std::string uci = m_engine->getBestMove(history, 10);
    auto move = parseUCIMove(uci);
    if (!move) return std::nullopt;

    if (validator.isLegalMove(board, *move))
        return move;

    return std::nullopt;
}

} // namespace chess

