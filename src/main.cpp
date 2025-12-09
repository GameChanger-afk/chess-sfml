#include <SFML/Graphics.hpp>
#include <memory>
#include "model/Board.hpp"
#include "view/SFMLRenderer.hpp"
#include "controller/GameController.hpp"
#include "controller/Player.hpp"
#include "controller/StockfishEngine.hpp"

using namespace chess;

int main()
{
    constexpr unsigned int WINDOW_SIZE = 800;
    sf::RenderWindow window(sf::VideoMode(WINDOW_SIZE, WINDOW_SIZE), "Chess Game");
    window.setFramerateLimit(60);

    Board board;
    SFMLRenderer renderer(WINDOW_SIZE);

    auto stockfish = std::make_shared<StockfishEngine>("engines/stockfish.exe");
    auto white = std::make_unique<HumanPlayer>(Color::White);
    auto black = std::make_unique<AIPlayer>(Color::Black, stockfish);

    GameController controller(board, std::move(white), std::move(black));

    while (window.isOpen())
    {
        sf::Event event;
        while (window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
            {
                window.close();
            }
            else if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left)
            {
                controller.onMousePressed(event.mouseButton.x, event.mouseButton.y, renderer.cellSize());
            }
            else if (event.type == sf::Event::MouseMoved)
            {
                controller.onMouseMoved(event.mouseMove.x, event.mouseMove.y);
            }
            else if (event.type == sf::Event::MouseButtonReleased && event.mouseButton.button == sf::Mouse::Left)
            {
                controller.onMouseReleased(event.mouseButton.x, event.mouseButton.y, renderer.cellSize());
            }
        }

        switch (controller.gameResult())
        {
        case GameResult::Check:
            window.setTitle("Chess - Check!");
            break;
        case GameResult::Checkmate:
            window.setTitle("Chess - Checkmate!");
            break;
        case GameResult::Stalemate:
            window.setTitle("Chess - Stalemate!");
            break;
        default:
            window.setTitle(controller.currentTurn() == Turn::White ? "Chess - White to move" : "Chess - Black to move");
            break;
        }

        window.clear(sf::Color(50, 50, 50));
        renderer.draw(window, board, controller.dragInfo());
        window.display();
    }

    return 0;
}