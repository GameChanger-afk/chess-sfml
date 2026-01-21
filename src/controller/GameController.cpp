#include "GameController.hpp"
#include "Player.hpp"
#include "AIEngine.hpp"
#include <algorithm>
#include <iostream>
#include <optional>

namespace chess
{

namespace
{
    Color turnColor(Turn turn)
    {
        return turn == Turn::White ? Color::White : Color::Black;
    }

    bool isPlayersPiece(const Board& board, const Position& pos, Color color)
    {
        const Piece* p = board.getPiece(pos);
        return p && p->color() == color;
    }
}

GameController::GameController(Board& board,
                               std::unique_ptr<Player> white,
                               std::unique_ptr<Player> black)
    : m_board(board)
    , m_white(std::move(white))
    , m_black(std::move(black))
{
}

bool GameController::isHumanTurn() const
{
    return (m_turn == Turn::White ? m_white : m_black)->isHuman();
}

bool GameController::onMousePressed(int mouseX, int mouseY, float cellSize)
{
    if (!isHumanTurn()) return false;

    int col = static_cast<int>(mouseX / cellSize);
    int row = static_cast<int>(mouseY / cellSize);
    Position pos{ row, col };
    if (!m_board.inBounds(pos)) return false;

    if (!isPlayersPiece(m_board, pos, turnColor(m_turn))) return false;

    m_dragInfo = DragInfo{ pos, m_board.getPiece(pos), sf::Vector2f(static_cast<float>(mouseX), static_cast<float>(mouseY)) };
    return true;
}

void GameController::onMouseMoved(int mouseX, int mouseY)
{
    if (m_dragInfo)
    {
        m_dragInfo->currentPixel = sf::Vector2f(static_cast<float>(mouseX), static_cast<float>(mouseY));
    }
}

void GameController::onMouseReleased(int mouseX, int mouseY, float cellSize)
{
    if (!m_dragInfo || !isHumanTurn())
    {
        m_dragInfo.reset();
        return;
    }

    int col = std::clamp(static_cast<int>(mouseX / cellSize), 0, Board::SIZE - 1);
    int row = std::clamp(static_cast<int>(mouseY / cellSize), 0, Board::SIZE - 1);

    Move move{ m_dragInfo->from, Position{ row, col }, std::nullopt };
    const Piece* moving = m_board.getPiece(m_dragInfo->from);
    if (moving && moving->type() == PieceType::Pawn)
    {
        if ((moving->color() == Color::White && row == 0) ||
            (moving->color() == Color::Black && row == Board::SIZE - 1))
        {
            move.promotion = PieceType::Queen; 
        }
    }

    if (m_validator.isLegalMove(m_board, move))
    {
        applyMove(move);
        switchTurn();
        playAIMoveIfNeeded();
    }

    m_dragInfo.reset();
}

void GameController::applyMove(const Move& move)
{
    m_validator.applyMove(m_board, move);
    m_history.push_back(m_validator.moveToUCI(move));
}

void GameController::switchTurn()
{
    m_turn = (m_turn == Turn::White) ? Turn::Black : Turn::White;
}

void GameController::playAIMoveIfNeeded()
{
    Player* current = (m_turn == Turn::White) ? m_white.get() : m_black.get();
    if (current->isHuman()) return;

    auto* ai = dynamic_cast<AIPlayer*>(current);
    if (!ai) return;

    auto move = ai->requestMove(m_board, m_validator, m_history);
    if (move && m_validator.isLegalMove(m_board, *move))
    {
        const Piece* moving = m_board.getPiece(move->from);
        if (moving && moving->type() == PieceType::Pawn &&
            ((moving->color() == Color::White && move->to.row == 0) ||
             (moving->color() == Color::Black && move->to.row == Board::SIZE - 1)))
        {
            if (!move->promotion) move->promotion = PieceType::Queen;
        }
        applyMove(*move);
        switchTurn();
    }
    else
    {
        std::cerr << "ERROR: AI failed to return a valid move. Game may be stuck!\n";
  
    }
}

GameResult GameController::evaluateResult() const
{
    Color currentColor = turnColor(m_turn);
    Position kingPos = m_board.findKing(currentColor);
    bool inCheck = m_validator.isSquareAttacked(m_board, kingPos, Board::opposite(currentColor));
    bool moves = m_validator.hasLegalMoves(m_board, currentColor);

    if (!moves)
    {
        return inCheck ? GameResult::Checkmate : GameResult::Stalemate;
    }
    if (inCheck) return GameResult::Check;
    return GameResult::Ongoing;
}

GameResult GameController::gameResult() const
{
    return evaluateResult();
}

} 

