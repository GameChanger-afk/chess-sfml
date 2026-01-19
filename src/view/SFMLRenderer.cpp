#include "SFMLRenderer.hpp"
#include <iostream>

namespace chess
{

namespace
{
    const sf::Color BOARD_LIGHT_COLOR(240, 217, 181);
    const sf::Color BOARD_DARK_COLOR(181, 136, 99);
    
    std::string textureKey(const Piece* piece)
    {
        if (!piece) return {};
        char color = piece->color() == Color::White ? 'w' : 'b';
        char type = 'P';
        switch (piece->type())
        {
        case PieceType::Pawn:   type = 'P'; break;
        case PieceType::Knight: type = 'N'; break;
        case PieceType::Bishop: type = 'B'; break;
        case PieceType::Rook:   type = 'R'; break;
        case PieceType::Queen:  type = 'Q'; break;
        case PieceType::King:   type = 'K'; break;
        default: break;
        }
        return std::string() + color + type;
    }
}

SFMLRenderer::SFMLRenderer(unsigned int windowSize, const std::string& assetsPath)
    : m_windowSize(windowSize)
    , m_cellSize(static_cast<float>(windowSize) / Board::SIZE)
    , m_lightColor(BOARD_LIGHT_COLOR)
    , m_darkColor(BOARD_DARK_COLOR)
{
    const char* names[] = { "wP","wN","wB","wR","wQ","wK","bP","bN","bB","bR","bQ","bK" };
    for (auto key : names)
    {
        sf::Texture tex;
        if (!tex.loadFromFile(assetsPath + key + ".png"))
        {
            std::cerr << "Failed to load texture: " << assetsPath << key << ".png\n";
            continue;
        }
        m_textures[key] = std::move(tex);
    }
}

const sf::Texture* SFMLRenderer::textureFor(const Piece* piece) const
{
    auto key = textureKey(piece);
    if (key.empty()) return nullptr;
    auto it = m_textures.find(key);
    if (it == m_textures.end()) return nullptr;
    return &it->second;
}

void SFMLRenderer::draw(sf::RenderWindow& window, const Board& board, const std::optional<DragInfo>& drag)
{
    for (unsigned int row = 0; row < Board::SIZE; ++row)
    {
        for (unsigned int col = 0; col < Board::SIZE; ++col)
        {
            sf::RectangleShape cell(sf::Vector2f(m_cellSize, m_cellSize));
            cell.setPosition(static_cast<float>(col) * m_cellSize, static_cast<float>(row) * m_cellSize);
            cell.setFillColor(((row + col) % 2 == 0) ? m_lightColor : m_darkColor);
            window.draw(cell);
        }
    }

    Position draggedPos{ -1, -1 };
    if (drag) draggedPos = drag->from;

    for (int row = 0; row < Board::SIZE; ++row)
    {
        for (int col = 0; col < Board::SIZE; ++col)
        {
            Position pos{ row, col };
            if (pos == draggedPos) continue; 

            const Piece* piece = board.getPiece(pos);
            const sf::Texture* tex = textureFor(piece);
            if (!tex) continue;

            sf::Sprite sprite(*tex);
            sprite.setPosition(static_cast<float>(col) * m_cellSize, static_cast<float>(row) * m_cellSize);
            sf::Vector2u texSize = tex->getSize();
            sprite.setScale(m_cellSize / static_cast<float>(texSize.x), m_cellSize / static_cast<float>(texSize.y));
            window.draw(sprite);
        }
    }

    drawDragged(window, drag);
}

void SFMLRenderer::drawDragged(sf::RenderWindow& window, const std::optional<DragInfo>& drag) const
{
    if (!drag) return;
    const sf::Texture* tex = textureFor(drag->piece);
    if (!tex) return;

    sf::Sprite sprite(*tex);
    sprite.setPosition(drag->currentPixel.x - m_cellSize / 2.0f, drag->currentPixel.y - m_cellSize / 2.0f);
    sf::Vector2u texSize = tex->getSize();
    sprite.setScale(m_cellSize / static_cast<float>(texSize.x), m_cellSize / static_cast<float>(texSize.y));
    window.draw(sprite);
}

} 

