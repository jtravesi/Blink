#pragma once

#include "Paddle.h"
#include "Brick.h"
#include <random>

class Game
{
public:
    Game();

    void UpdateEvents();
    void Update();
    void Render();

    bool IsRunning() const;

private:
    enum class Mode
    {
        Serve,  // The ball rests on the paddle until the player launches it
        Play
    };

    sf::RenderWindow window;

    bool running = true;
    sf::Clock dtClock;
    static constexpr float maxFrameTime = 1.0f / 30.0f;
    static constexpr float maxBallStep = 3.0f;

    static constexpr unsigned int screenWidth = 800;
    static constexpr unsigned int screenHeight = 600;

    // Rules
    static constexpr int startLives = 3;
    static constexpr float maxLaunchAngle = 0.5f;  // radians from vertical
    Mode mode = Mode::Serve;
    int lives = startLives;
    std::mt19937 rng{ std::random_device{}() };

    // Entities
    sf::FloatRect walls;
    Ball ball;
    Paddle paddle;
    static constexpr int numRows = 2;
    static constexpr int numCols = 9;
    Brick bricks[numRows][numCols];

    void BuildBricks();
    void PlaceBallOnPaddle();
    void LaunchBall();
    void LoseLife();
};
