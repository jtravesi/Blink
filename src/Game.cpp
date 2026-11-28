#include "Game.h"
#include <algorithm>
#include <cmath>

Game::Game()
    :
    window(sf::VideoMode({ screenWidth, screenHeight }), "Blink"),
    walls({ 0.0f, 0.0f }, { screenWidth, screenHeight }),
    ball({ screenWidth / 2.0f, screenHeight / 2.0f }, { 0.0f, 1.0f }),
    paddle({ screenWidth / 3.0f, 8.0f * screenHeight / 10.0f })
{

    for (int rows = 0; rows < numRows; ++rows)
    {
        for (int cols = 0; cols < numCols; ++cols)
        {
            bricks[rows][cols] = Brick({ 50.0f + cols * Brick::GetWidth(), 50.0f + rows * Brick::GetHeight() }, sf::Color::Green);
        }
    }

    window.setFramerateLimit(120);
}

Game::~Game()
{
}

void Game::UpdateEvents()
{
    while (const std::optional event = window.pollEvent())
    {
        if (event->is<sf::Event::Closed>())
            running = false;
    }
}

void Game::Update()
{
    // A long pause between frames (dragging the window, for example) would
    // move the ball a long way at once, so cap the frame time: the game
    // slows down instead.
    const float dt = std::min(dtClock.restart().asSeconds(), maxFrameTime);

    paddle.Update(dt, walls);

    // Move the ball in steps shorter than its radius, so a fast ball can't
    // skip over a brick or the paddle between two frames.
    const int steps = std::max(1, static_cast<int>(std::ceil(ball.GetSpeed() * dt / maxBallStep)));
    const float stepTime = dt / steps;

    for (int step = 0; step < steps; ++step)
    {
        ball.Update(stepTime);
        ball.DoWallCollisions(walls);

        if (ball.Falls(walls.position.y + walls.size.y))
        {
            ball.Respawn();
        }

        paddle.DoBallCollision(ball);

        // Break at most one brick per step. Where two bricks meet, the ball
        // touches both at once, and bouncing off each would cancel out.
        bool hitBrick = false;
        for (int rows = 0; rows < numRows && !hitBrick; ++rows)
        {
            for (int cols = 0; cols < numCols && !hitBrick; ++cols)
            {
                hitBrick = bricks[rows][cols].DoBallCollision(ball);
            }
        }
    }
}

void Game::Render()
{
    window.clear();
    // Render things here
    ball.Render(window);
    paddle.Render(window);
    for (int rows = 0; rows < numRows; ++rows)
    {
        for (int cols = 0; cols < numCols; ++cols)
        {
            bricks[rows][cols].Render(window);
        }
    }
    //
    window.display();
}

bool Game::IsRunning() const
{
    return running;
}
