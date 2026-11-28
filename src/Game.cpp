#include "Game.h"
#include "Levels.h"
#include "Resources.h"
#include <algorithm>
#include <cmath>

Game::Game()
    :
    walls({ 0.0f, hudHeight }, { screenWidth, screenHeight - hudHeight }),
    paddle({ (screenWidth - Paddle::GetWidth()) / 2.0f, screenHeight - 60.0f })
{
    if (!font.openFromFile(ResourcePath("Fonts/PixelOperator8.ttf")))
    {
        sf::err() << "Could not load the font\n";
    }
    font.setSmooth(false);

    if (!paddleBuffer.loadFromFile(ResourcePath("Audio/paddle.wav")) ||
        !brickBuffer.loadFromFile(ResourcePath("Audio/brick.wav")) ||
        !wallBuffer.loadFromFile(ResourcePath("Audio/wall.wav")) ||
        !loseBuffer.loadFromFile(ResourcePath("Audio/lose.wav")) ||
        !levelBuffer.loadFromFile(ResourcePath("Audio/level.wav")))
    {
        sf::err() << "Could not load the sounds\n";
    }

    hudLine.setSize({ static_cast<float>(screenWidth), 2.0f });
    hudLine.setPosition({ 0.0f, hudHeight - 2.0f });
    hudLine.setFillColor(sf::Color(90, 90, 90));

    dimmer.setSize({ static_cast<float>(screenWidth), static_cast<float>(screenHeight) });
    dimmer.setFillColor(sf::Color(0, 0, 0, 170));

    BuildBricks();
    PlaceBallOnPaddle();
    UpdateHud();
    ShowMessage("BLINK", "Press Space to start", "Left and Right move the paddle. Esc quits.");
}

void Game::HandleKey(sf::Keyboard::Key key)
{
    if (key != sf::Keyboard::Key::Space)
    {
        return;
    }

    if (mode == Mode::Serve)
    {
        LaunchBall();
    }
    else if (OnScreen())
    {
        NewGame();
    }
}

void Game::Update(float dt, float steer)
{
    if (OnScreen())
    {
        return;
    }

    paddle.Update(dt, steer, walls);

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
        if (ball.DoWallCollisions(walls))
        {
            wallSound.play();
        }

        if (ball.Falls(walls.position.y + walls.size.y))
        {
            LoseLife();
            return;
        }

        if (paddle.DoBallCollision(ball))
        {
            paddleSound.play();
        }

        // Break at most one brick per step. Where two bricks meet, the ball
        // touches both at once, and bouncing off each would cancel out.
        for (Brick& brick : bricks)
        {
            if (brick.DoBallCollision(ball))
            {
                score += brick.GetPoints();
                --bricksLeft;
                ball.IncrementSpeed();
                // Higher rows, which are worth more, sound higher.
                brickSound.setPitch(1.0f + (brick.GetPoints() - 10) / 100.0f);
                brickSound.play();
                UpdateHud();
                break;
            }
        }

        if (bricksLeft == 0)
        {
            ClearLevel();
            return;
        }
    }
}

void Game::Render(sf::RenderTarget& target) const
{
    ball.Render(target);
    paddle.Render(target);
    for (const Brick& brick : bricks)
    {
        brick.Render(target);
    }
    target.draw(hudLine);
    target.draw(scoreText);
    target.draw(levelText);
    target.draw(livesText);
    RenderOverlay(target);
}

void Game::NewGame()
{
    lives = startLives;
    score = 0;
    StartLevel(0);
}

void Game::StartLevel(int index)
{
    level = index;
    BuildBricks();
    PlaceBallOnPaddle();
    UpdateHud();
    ShowMessage("", "LEVEL " + std::to_string(level + 1), "Press Space to launch");
    mode = Mode::Serve;
}

void Game::BuildBricks()
{
    // Centre the wall horizontally, a little below the status bar.
    const float left = (screenWidth - levelColumns * Brick::GetWidth()) / 2.0f;
    const float top = hudHeight + 40.0f;

    bricks.clear();
    const Layout& layout = levels[level];
    for (int row = 0; row < levelRows; ++row)
    {
        for (int col = 0; col < levelColumns; ++col)
        {
            const BrickStyle style = StyleFor(layout[row][col]);
            if (style.points > 0)
            {
                bricks.emplace_back(sf::Vector2f(left + col * Brick::GetWidth(), top + row * Brick::GetHeight()),
                                    style.color, style.points);
            }
        }
    }
    bricksLeft = static_cast<int>(bricks.size());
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
    ball.Launch({ std::sin(a), -std::cos(a) }, launchSpeed + level * levelSpeedUp);
    ShowMessage("", "");
    mode = Mode::Play;
}

void Game::LoseLife()
{
    loseSound.play();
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

void Game::ClearLevel()
{
    levelSound.play();
    if (level + 1 < static_cast<int>(levels.size()))
    {
        StartLevel(level + 1);
    }
    else
    {
        PlaceBallOnPaddle();
        ShowMessage("YOU WIN!", "Score " + std::to_string(score), "Press Space to play again");
        mode = Mode::Victory;
    }
}

bool Game::OnScreen() const
{
    return mode == Mode::Title || mode == Mode::GameOver || mode == Mode::Victory;
}

void Game::UpdateHud()
{
    const float y = std::round((hudHeight - textSize) / 2.0f);

    scoreText.setString("SCORE " + std::to_string(score));
    scoreText.setPosition({ 16.0f, y });

    levelText.setString("LEVEL " + std::to_string(level + 1));
    levelText.setPosition({ std::round((screenWidth - levelText.getLocalBounds().size.x) / 2.0f), y });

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

    // Without a title, the lines sit between the bricks and the paddle.
    const bool hasTitle = !title.isEmpty();
    place(titleText, title, 256.0f);
    place(lineText, line, hasTitle ? 336.0f : 344.0f);
    place(secondLineText, secondLine, hasTitle ? 368.0f : 376.0f);
}

void Game::RenderOverlay(sf::RenderTarget& target) const
{
    if (OnScreen())
    {
        target.draw(dimmer);
        target.draw(titleText);
    }
    target.draw(lineText);
    target.draw(secondLineText);
}
