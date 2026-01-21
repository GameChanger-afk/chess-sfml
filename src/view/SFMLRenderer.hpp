#pragma once

#include <optional>
#include <unordered_map>
#include <SFML/Graphics.hpp>
#include "Renderer.hpp"

namespace chess
{

class SFMLRenderer : public Renderer
{
public:
    explicit SFMLRenderer(unsigned int windowSize = 800, const std::string& assetsPath = "assets/pieces/");

    void draw(sf::RenderWindow& window, const Board& board, const std::optional<DragInfo>& drag) override;
    float cellSize() const override { return m_cellSize; }

private:
    const sf::Texture* textureFor(const Piece* piece) const;
    void drawDragged(sf::RenderWindow& window, const std::optional<DragInfo>& drag) const;

    unsigned int m_windowSize;
    float m_cellSize;
    sf::Color m_lightColor;
    sf::Color m_darkColor;
    std::unordered_map<std::string, sf::Texture> m_textures;
};

} // namespace chess

