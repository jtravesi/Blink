#pragma once

#include "Paddle.h"
#include "Brick.h"
#include <SFML/Audio.hpp>
#include <random>
#include <vector>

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
        GameOver,
        Victory
    };

    static constexpr float maxBallStep = 3.0f;

    // Rules
    static constexpr int startLives = 3;
    static constexpr float maxLaunchAngle = 0.5f;  // radians from vertical
    // Ball speed when it leaves the paddle, in pixels per second. Each
    // level starts faster, and every brick speeds the ball up a little.
    static constexpr float launchSpeed = 400.0f;
    static constexpr float levelSpeedUp = 50.0f;
    Mode mode = Mode::Title;
    int level = 0;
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
    sf::Text levelText{ font, "", textSize };
    sf::Text livesText{ font, "", textSize };
    sf::Text titleText{ font, "", titleSize };
    sf::Text lineText{ font, "", textSize };
    sf::Text secondLineText{ font, "", textSize };
    sf::RectangleShape hudLine;
    sf::RectangleShape dimmer;

    // Sounds. Each has its own buffer, so one never cuts off another.
    sf::SoundBuffer paddleBuffer;
    sf::SoundBuffer brickBuffer;
    sf::SoundBuffer wallBuffer;
    sf::SoundBuffer loseBuffer;
    sf::SoundBuffer levelBuffer;
    sf::Sound paddleSound{ paddleBuffer };
    sf::Sound brickSound{ brickBuffer };
    sf::Sound wallSound{ wallBuffer };
    sf::Sound loseSound{ loseBuffer };
    sf::Sound levelSound{ levelBuffer };

    // Entities
    sf::FloatRect walls;
    Ball ball;
    Paddle paddle;
    std::vector<Brick> bricks;
    int bricksLeft = 0;

    void NewGame();
    void StartLevel(int index);
    void BuildBricks();
    void PlaceBallOnPaddle();
    void LaunchBall();
    void LoseLife();
    void ClearLevel();
    // True on the title, game over and victory screens
    bool OnScreen() const;
    void UpdateHud();
    // Text in the middle of the screen: a big title and up to two lines
    void ShowMessage(const sf::String& title, const sf::String& line, const sf::String& secondLine = "");
    void RenderOverlay(sf::RenderTarget& target) const;
};
