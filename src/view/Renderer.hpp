#pragma once

#include <optional>
#include <SFML/Graphics.hpp>
#include "model/Board.hpp"
#include "controller/GameController.hpp"

namespace chess
{

class Renderer
{
public:
    virtual ~Renderer() = default;
    virtual void draw(sf::RenderWindow& window, const Board& board, const std::optional<DragInfo>& drag) = 0;
    virtual float cellSize() const = 0;
};

} // namespace chess

