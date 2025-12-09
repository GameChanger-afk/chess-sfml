#pragma once

#include <memory>
#include <optional>
#include <vector>
#include <SFML/System/Vector2.hpp>

#include "model/Board.hpp"
#include "controller/MoveValidator.hpp"
#include "controller/Player.hpp"

namespace chess
{

enum class Turn
{
    White,
    Black
};

enum class GameResult
{
    Ongoing,
    Check,
    Checkmate,
    Stalemate
};

struct DragInfo
{
    Position from;
    const Piece* piece = nullptr;
    sf::Vector2f currentPixel;
};

class GameController
{
public:
    GameController(Board& board,
                   std::unique_ptr<Player> white,
                   std::unique_ptr<Player> black);

    bool onMousePressed(int mouseX, int mouseY, float cellSize);
    void onMouseMoved(int mouseX, int mouseY);
    void onMouseReleased(int mouseX, int mouseY, float cellSize);

    Turn currentTurn() const { return m_turn; }
    GameResult gameResult() const;
    std::optional<DragInfo> dragInfo() const { return m_dragInfo; }
    const Board& board() const { return m_board; }

private:
    bool isHumanTurn() const;
    void applyMove(const Move& move);
    void switchTurn();
    void playAIMoveIfNeeded();
    GameResult evaluateResult() const;

    Board& m_board;
    MoveValidator m_validator;
    std::unique_ptr<Player> m_white;
    std::unique_ptr<Player> m_black;
    Turn m_turn = Turn::White;
    std::vector<std::string> m_history;
    std::optional<DragInfo> m_dragInfo;
};

} // namespace chess

