#pragma once

#include "Paddle.h"
#include "Brick.h"

class Game
{
public:
    Game();
    ~Game();

    void UpdateEvents();
    void Update();
    void Render();

    bool IsRunning() const;
    // User functions here

    //
private:
    sf::RenderWindow window;

    bool running = true;
    sf::Clock dtClock;
    static constexpr float maxFrameTime = 1.0f / 30.0f;
    static constexpr float maxBallStep = 3.0f;

    static constexpr unsigned int screenWidth = 800;
    static constexpr unsigned int screenHeight = 600;

    // User variables here
    /* Entities */
    sf::FloatRect walls;
    Ball ball;
    Paddle paddle;
    static constexpr int numRows = 2;
    static constexpr int numCols = 9;
    Brick bricks[numRows][numCols];
    //
};
