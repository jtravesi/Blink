#pragma once

#include "Ball.h"

class Brick
{
public:
    // Constructor
    Brick(sf::Vector2f pos, sf::Color color, int points);

    // Update. Returns true if the ball hit the brick.
    bool DoBallCollision(Ball& ball);

    // Render
    void Render(sf::RenderTarget& target) const;

    // Getters
    bool IsDestroyed() const;
    int GetPoints() const;
    static float GetWidth();
    static float GetHeight();

private:
    // Appearance
    static constexpr float width = 75.0f;
    static constexpr float height = 25.0f;
    static constexpr float padding = 3.0f;
    sf::RectangleShape shape;

    // State
    int points;
    bool isDestroyed = false;
};
