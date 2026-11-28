#include "Ball.h"
#include <cmath>

Ball::Ball(const sf::Vector2f& startPos, const sf::Vector2f& startDir)
    :
    startPos(startPos),
    startDir(startDir),
    pos(startPos),
    prevPos(startPos),
    dir(startDir),
    speed(startSpeed)
{
    NormalizeDir();

    ball.setPosition(pos);
    ball.setRadius(radius);
    ball.setFillColor(sf::Color::Magenta);
}

void Ball::Render(sf::RenderTarget& target)
{
    target.draw(ball);
}

void Ball::Update(const float& dt)
{
    prevPos = pos;
    pos += dir * speed * dt;
    ball.setPosition(pos);
}

void Ball::Rebound(sf::Vector2f dir)
{
    this->dir = dir;
    NormalizeDir();
}

void Ball::IncrementSpeed()
{
    speed += speedRate;
}

void Ball::Respawn()
{
    pos = startPos;
    dir = startDir;
    speed = startSpeed;
}

bool Ball::Falls(float bottomWalls) const
{
    const float margin = 200.0f;
    if (pos.y > bottomWalls + margin)
    {
        return true;
    }

    return false;
}

bool Ball::DoWallCollisions(const sf::FloatRect& walls)
{
    const float right = walls.position.x + walls.size.x;

    // Put the ball back on the wall and point it away from it. Flipping the
    // direction alone would leave a ball that went past the wall bouncing
    // back and forth outside it.
    bool hit = false;

    if (pos.y <= walls.position.y)
    {
        pos.y = walls.position.y;
        dir.y = std::abs(dir.y);
        hit = true;
    }

    if (pos.x <= walls.position.x)
    {
        pos.x = walls.position.x;
        dir.x = std::abs(dir.x);
        hit = true;
    }
    else if (pos.x + 2.0f * radius >= right)
    {
        pos.x = right - 2.0f * radius;
        dir.x = -std::abs(dir.x);
        hit = true;
    }

    ball.setPosition(pos);
    return hit;
}

void Ball::SetPosition(sf::Vector2f pos)
{
    this->pos = pos;
    ball.setPosition(pos);
}

void Ball::SetDirection(sf::Vector2f dir)
{
    this->dir = dir;
}

sf::FloatRect Ball::GetRect() const
{
    return ball.getGlobalBounds();
}

sf::FloatRect Ball::GetPreviousRect() const
{
    return { prevPos, { 2.0f * radius, 2.0f * radius } };
}

const sf::Vector2f Ball::GetPosition() const
{
    return pos;
}

const sf::Vector2f Ball::GetDirection() const
{
    return dir;
}

float Ball::GetSpeed() const
{
    return speed;
}

void Ball::NormalizeDir()
{
    const float norm = std::sqrt(dir.x * dir.x + dir.y * dir.y);

    dir /= norm;
}
