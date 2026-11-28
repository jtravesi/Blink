#pragma once

#include "Paddle.h"
#include "Brick.h"
#include <random>

class Game
{
public:
    static constexpr unsigned int screenWidth = 800;
    static constexpr unsigned int screenHeight = 600;

    Game();

    void HandleKey(sf::Keyboard::Key key);
    // steer is -1 to move the paddle left, 1 to move it right, 0 to stop
    void Update(float dt, float steer);
    void Render(sf::RenderTarget& target) const;

private:
    enum class Mode
    {
        Title,
        Serve,  // The ball rests on the paddle until the player launches it
        Play,
        GameOver
    };

    static constexpr float maxBallStep = 3.0f;

    // Rules
    static constexpr int startLives = 3;
    static constexpr float maxLaunchAngle = 0.5f;  // radians from vertical
    static constexpr int pointsPerBrick = 10;
    Mode mode = Mode::Title;
    int lives = startLives;
    int score = 0;
    std::mt19937 rng{ std::random_device{}() };

    // Text. Pixel Operator 8 is drawn on an 8 pixel grid, so it stays
    // sharp at multiples of 8.
    static constexpr float hudHeight = 40.0f;
    static constexpr unsigned int textSize = 16;
    static constexpr unsigned int titleSize = 48;
    sf::Font font;
    sf::Text scoreText{ font, "", textSize };
    sf::Text livesText{ font, "", textSize };
    sf::Text titleText{ font, "", titleSize };
    sf::Text lineText{ font, "", textSize };
    sf::Text secondLineText{ font, "", textSize };
    sf::RectangleShape hudLine;
    sf::RectangleShape dimmer;

    // Entities
    sf::FloatRect walls;
    Ball ball;
    Paddle paddle;
    static constexpr int numRows = 2;
    static constexpr int numCols = 9;
    Brick bricks[numRows][numCols];

    void NewGame();
    void BuildBricks();
    void PlaceBallOnPaddle();
    void LaunchBall();
    void LoseLife();
    void UpdateHud();
    // Text in the middle of the screen: a big title and up to two lines
    void ShowMessage(const sf::String& title, const sf::String& line, const sf::String& secondLine = "");
    void RenderOverlay(sf::RenderTarget& target) const;
};
