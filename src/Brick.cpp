#include "Brick.h"
#include <cmath>

Brick::Brick(sf::Vector2f pos, sf::Color color, int points)
    :
    points(points)
{
    shape.setPosition(pos);
    shape.setFillColor(color);
    shape.setOutlineThickness(-padding);
    shape.setOutlineColor(sf::Color::Black);
    shape.setSize({ width, height });
}

bool Brick::DoBallCollision(Ball& ball)
{
    if (isDestroyed)
    {
        return false;
    }

    const sf::FloatRect ballRect = ball.GetRect();
    const sf::FloatRect brickRect = shape.getGlobalBounds();

    if (!ballRect.findIntersection(brickRect))
    {
        return false;
    }

    isDestroyed = true;

    // Find the face the ball came in through from where it was one step
    // earlier. If it was already level with the brick horizontally, it came
    // from above or below; if it was level vertically, it came from a side;
    // if neither, it hit a corner and bounces back on both axes.
    const sf::FloatRect prev = ball.GetPreviousRect();
    const bool overlappedX = prev.position.x < brickRect.position.x + brickRect.size.x
        && prev.position.x + prev.size.x > brickRect.position.x;
    const bool overlappedY = prev.position.y < brickRect.position.y + brickRect.size.y
        && prev.position.y + prev.size.y > brickRect.position.y;

    const sf::Vector2f ballCenter = ballRect.getCenter();
    const sf::Vector2f brickCenter = brickRect.getCenter();
    sf::Vector2f pos = ball.GetPosition();
    sf::Vector2f dir = ball.GetDirection();

    // Bounce away from the brick and move the ball out of it, so it can't
    // touch the same face again on the next step.
    if (overlappedX || !overlappedY)
    {
        if (ballCenter.y < brickCenter.y)
        {
            pos.y = brickRect.position.y - ballRect.size.y;
            dir.y = -std::abs(dir.y);
        }
        else
        {
            pos.y = brickRect.position.y + brickRect.size.y;
            dir.y = std::abs(dir.y);
        }
    }
    if (!overlappedX)
    {
        if (ballCenter.x < brickCenter.x)
        {
            pos.x = brickRect.position.x - ballRect.size.x;
            dir.x = -std::abs(dir.x);
        }
        else
        {
            pos.x = brickRect.position.x + brickRect.size.x;
            dir.x = std::abs(dir.x);
        }
    }

    ball.SetPosition(pos);
    ball.SetDirection(dir);
    return true;
}

void Brick::Render(sf::RenderTarget& target) const
{
    if (!isDestroyed)
    {
        target.draw(shape);
    }
}

bool Brick::IsDestroyed() const
{
    return isDestroyed;
}

int Brick::GetPoints() const
{
    return points;
}

float Brick::GetWidth()
{
    return width;
}

float Brick::GetHeight()
{
    return height;
}
