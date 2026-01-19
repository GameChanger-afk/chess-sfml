#include <SFML/Graphics.hpp>
#include <memory>
#include <unordered_map>
#include <functional>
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

    std::unordered_map<sf::Event::EventType, std::function<void(const sf::Event&)>> eventHandlers;

    eventHandlers[sf::Event::Closed] = [&](const sf::Event&) {
        window.close();
    };

    eventHandlers[sf::Event::MouseButtonPressed] = [&](const sf::Event& event) {
        if (event.mouseButton.button == sf::Mouse::Left) {
            controller.onMousePressed(event.mouseButton.x, event.mouseButton.y, renderer.cellSize());
        }
    };

    eventHandlers[sf::Event::MouseMoved] = [&](const sf::Event& event) {
        controller.onMouseMoved(event.mouseMove.x, event.mouseMove.y);
    };

    eventHandlers[sf::Event::MouseButtonReleased] = [&](const sf::Event& event) {
        if (event.mouseButton.button == sf::Mouse::Left) {
            controller.onMouseReleased(event.mouseButton.x, event.mouseButton.y, renderer.cellSize());
        }
    };

    std::unordered_map<GameResult, std::string> resultTitles = {
        {GameResult::Check, "Chess - Check!"},
        {GameResult::Checkmate, "Chess - Checkmate!"},
        {GameResult::Stalemate, "Chess - Stalemate!"}
    };

    while (window.isOpen())
    {
        sf::Event event;
        while (window.pollEvent(event))
        {
            auto handler = eventHandlers.find(event.type);
            if (handler != eventHandlers.end()) {
                handler->second(event);
            }
        }

        auto result = controller.gameResult();
        auto titleIt = resultTitles.find(result);
        if (titleIt != resultTitles.end()) {
            window.setTitle(titleIt->second);
        } else {
            window.setTitle(controller.currentTurn() == Turn::White ?
                "Chess - White to move" : "Chess - Black to move");
        }

        window.clear(sf::Color(50, 50, 50));
        renderer.draw(window, board, controller.dragInfo());
        window.display();
    }

    return 0;
}