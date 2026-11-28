#include "Game.h"
#include <algorithm>

int main()
{
    sf::RenderWindow window(sf::VideoMode({ Game::screenWidth, Game::screenHeight }), "Blink",
                            sf::Style::Titlebar | sf::Style::Close);
    window.setFramerateLimit(120);

    Game game;
    sf::Clock clock;

    // A long pause between frames (dragging the window, for example) would
    // move the ball a long way at once, so cap the frame time: the game
    // slows down instead.
    constexpr float maxFrameTime = 1.0f / 30.0f;

    while (window.isOpen())
    {
        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
            {
                window.close();
            }
            else if (const auto* key = event->getIf<sf::Event::KeyPressed>())
            {
                if (key->code == sf::Keyboard::Key::Escape)
                {
                    window.close();
                }
                else
                {
                    game.HandleKey(key->code);
                }
            }
        }

        if (!window.isOpen())
        {
            break;
        }

        const float dt = std::min(clock.restart().asSeconds(), maxFrameTime);

        // sf::Keyboard reads the global keyboard state, so the arrow keys
        // would move the paddle while typing in another application. Pause
        // instead while the window is in the background. It is still drawn,
        // and display() keeps the frame limit.
        if (window.hasFocus())
        {
            float steer = 0.0f;
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left))
            {
                steer -= 1.0f;
            }
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right))
            {
                steer += 1.0f;
            }

            game.Update(dt, steer);
        }

        window.clear();
        game.Render(window);
        window.display();
    }

    return 0;
}
