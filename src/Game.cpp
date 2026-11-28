#include "Game.h"
#include "Resources.h"
#include <algorithm>
#include <cmath>

Game::Game()
    :
    window(sf::VideoMode({ screenWidth, screenHeight }), "Blink", sf::Style::Titlebar | sf::Style::Close),
    walls({ 0.0f, hudHeight }, { screenWidth, screenHeight - hudHeight }),
    paddle({ (screenWidth - Paddle::GetWidth()) / 2.0f, screenHeight - 60.0f })
{
    if (!font.openFromFile(ResourcePath("Fonts/PixelOperator8.ttf")))
    {
        sf::err() << "Could not load the font\n";
    }
    font.setSmooth(false);

    hudLine.setSize({ static_cast<float>(screenWidth), 2.0f });
    hudLine.setPosition({ 0.0f, hudHeight - 2.0f });
    hudLine.setFillColor(sf::Color(90, 90, 90));

    dimmer.setSize({ static_cast<float>(screenWidth), static_cast<float>(screenHeight) });
    dimmer.setFillColor(sf::Color(0, 0, 0, 170));

    BuildBricks();
    PlaceBallOnPaddle();
    UpdateHud();
    ShowMessage("BLINK", "Press Space to start", "Left and Right move the paddle. Esc quits.");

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
            else if (key->code == sf::Keyboard::Key::Space)
            {
                if (mode == Mode::Serve)
                {
                    LaunchBall();
                }
                else if (mode == Mode::Title || mode == Mode::GameOver)
                {
                    NewGame();
                }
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

    if (mode == Mode::Title || mode == Mode::GameOver)
    {
        return;
    }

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
        if (hitBrick)
        {
            score += pointsPerBrick;
            UpdateHud();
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
    window.draw(hudLine);
    window.draw(scoreText);
    window.draw(livesText);
    RenderOverlay();
    window.display();
}

bool Game::IsRunning() const
{
    return running;
}

void Game::NewGame()
{
    lives = startLives;
    score = 0;
    BuildBricks();
    PlaceBallOnPaddle();
    UpdateHud();
    ShowMessage("", "Press Space to launch");
    mode = Mode::Serve;
}

void Game::BuildBricks()
{
    for (int rows = 0; rows < numRows; ++rows)
    {
        for (int cols = 0; cols < numCols; ++cols)
        {
            bricks[rows][cols] = Brick({ 50.0f + cols * Brick::GetWidth(), hudHeight + 40.0f + rows * Brick::GetHeight() }, sf::Color::Green);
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
    ShowMessage("", "");
    mode = Mode::Play;
}

void Game::LoseLife()
{
    --lives;
    UpdateHud();
    PlaceBallOnPaddle();

    if (lives == 0)
    {
        ShowMessage("GAME OVER", "Score " + std::to_string(score), "Press Space to play again");
        mode = Mode::GameOver;
    }
    else
    {
        ShowMessage("", "Press Space to launch");
        mode = Mode::Serve;
    }
}

void Game::UpdateHud()
{
    const float y = std::round((hudHeight - textSize) / 2.0f);

    scoreText.setString("SCORE " + std::to_string(score));
    scoreText.setPosition({ 16.0f, y });

    livesText.setString("LIVES " + std::to_string(lives));
    livesText.setPosition({ std::round(screenWidth - 16.0f - livesText.getLocalBounds().size.x), y });
}

void Game::ShowMessage(const sf::String& title, const sf::String& line, const sf::String& secondLine)
{
    // Centre each line horizontally, on whole pixels so the font stays sharp.
    auto place = [](sf::Text& text, const sf::String& string, float y)
    {
        text.setString(string);
        text.setPosition({ std::round((screenWidth - text.getLocalBounds().size.x) / 2.0f), y });
    };

    // Without a title, the line sits between the bricks and the paddle.
    place(titleText, title, 200.0f);
    place(lineText, line, title.isEmpty() ? 360.0f : 300.0f);
    place(secondLineText, secondLine, 340.0f);
}

void Game::RenderOverlay()
{
    if (mode == Mode::Title || mode == Mode::GameOver)
    {
        window.draw(dimmer);
        window.draw(titleText);
    }
    window.draw(lineText);
    window.draw(secondLineText);
}
