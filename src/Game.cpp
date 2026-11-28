#include "Game.h"
#include <algorithm>
#include <cmath>

Game::Game()
    :
    window(sf::VideoMode({ screenWidth, screenHeight }), "Blink", sf::Style::Titlebar | sf::Style::Close),
    walls({ 0.0f, 0.0f }, { screenWidth, screenHeight }),
    paddle({ (screenWidth - Paddle::GetWidth()) / 2.0f, screenHeight - 60.0f })
{
    BuildBricks();
    PlaceBallOnPaddle();

    window.setFramerateLimit(120);
}

void Game::UpdateEvents()
{
    while (const std::optional event = window.pollEvent())
    {
        if (event->is<sf::Event::Closed>())
        {
            running = false;
        }
        else if (const auto* key = event->getIf<sf::Event::KeyPressed>())
        {
            if (key->code == sf::Keyboard::Key::Escape)
            {
                running = false;
            }
            else if (key->code == sf::Keyboard::Key::Space && mode == Mode::Serve)
            {
                LaunchBall();
            }
        }
    }
}

void Game::Update()
{
    // A long pause between frames (dragging the window, for example) would
    // move the ball a long way at once, so cap the frame time: the game
    // slows down instead.
    const float dt = std::min(dtClock.restart().asSeconds(), maxFrameTime);

    paddle.Update(dt, walls);

    if (mode == Mode::Serve)
    {
        PlaceBallOnPaddle();
        return;
    }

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
            LoseLife();
            return;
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
    ball.Render(window);
    paddle.Render(window);
    for (int rows = 0; rows < numRows; ++rows)
    {
        for (int cols = 0; cols < numCols; ++cols)
        {
            bricks[rows][cols].Render(window);
        }
    }
    window.display();
}

bool Game::IsRunning() const
{
    return running;
}

void Game::BuildBricks()
{
    for (int rows = 0; rows < numRows; ++rows)
    {
        for (int cols = 0; cols < numCols; ++cols)
        {
            bricks[rows][cols] = Brick({ 50.0f + cols * Brick::GetWidth(), 50.0f + rows * Brick::GetHeight() }, sf::Color::Green);
        }
    }
}

void Game::PlaceBallOnPaddle()
{
    const sf::FloatRect paddleRect = paddle.GetRect();
    ball.SetPosition({ paddleRect.getCenter().x - Ball::GetDiameter() / 2.0f,
                       paddleRect.position.y - Ball::GetDiameter() });
}

void Game::LaunchBall()
{
    // Straight up, give or take a random angle, so no two serves are alike.
    std::uniform_real_distribution<float> angle(-maxLaunchAngle, maxLaunchAngle);
    const float a = angle(rng);
    ball.Launch({ std::sin(a), -std::cos(a) });
    mode = Mode::Play;
}

void Game::LoseLife()
{
    --lives;
    if (lives == 0)
    {
        // Out of lives: start over.
        lives = startLives;
        BuildBricks();
    }
    PlaceBallOnPaddle();
    mode = Mode::Serve;
}
