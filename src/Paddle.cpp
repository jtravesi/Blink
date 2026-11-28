#include "Paddle.h"
#include <algorithm>

Paddle::Paddle(sf::Vector2f pos)
    :
    pos(pos)
{
    paddle.setPosition(pos);
    paddle.setFillColor(sf::Color::Yellow);
    paddle.setSize(sf::Vector2f(width, height));

    wing1.setPosition(pos);
    wing1.setFillColor(sf::Color::Blue);
    wing1.setSize(sf::Vector2f(wingWidth, height));
    wing2.setPosition({ pos.x + width - wingWidth, pos.y });
    wing2.setFillColor(sf::Color::Blue);
    wing2.setSize(sf::Vector2f(wingWidth, height));
}

void Paddle::Render(sf::RenderTarget& target) const
{
    target.draw(paddle);
    target.draw(wing1);
    target.draw(wing2);
}

void Paddle::Update(float dt, const sf::FloatRect& walls)
{
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left))
    {
        pos.x -= speed * dt;
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right))
    {
        pos.x += speed * dt;
    }

    pos.x = ClampScreen(pos.x, walls);

    SetPosition(pos);
}

bool Paddle::DoBallCollision(Ball& ball) const
{
    sf::FloatRect paddleRect = paddle.getGlobalBounds();
    sf::FloatRect ballRect = ball.GetRect();

    // Only a falling ball that is still above the paddle bounces. Once its
    // centre has dropped below the top of the paddle it is lost, even if the
    // paddle slides under it.
    const sf::Vector2f ballCenter = ballRect.getCenter();
    const bool falling = ball.GetDirection().y > 0.0f;
    const bool abovePaddle = ballCenter.y <= paddleRect.position.y;

    if (falling && abovePaddle && paddleRect.findIntersection(ballRect))
    {
        // The further from the centre of the paddle, the wider the angle.
        const float distFromCenter = ballCenter.x - (pos.x + width / 2.0f);
        const float ratio = std::clamp(distFromCenter / (width / 2.0f), -1.0f, 1.0f);

        ball.SetPosition({ ballRect.position.x, paddleRect.position.y - ballRect.size.y });
        ball.Rebound({ ratio, -1.0f });
        return true;
    }

    return false;
}

float Paddle::ClampScreen(float x, const sf::FloatRect& walls) const
{
    const float wallsRight = walls.position.x + walls.size.x;
    if (x <= walls.position.x)
    {
        return walls.position.x;
    }
    else if (x + width > wallsRight)
    {
        return wallsRight - width;
    }

    return x;
}

void Paddle::SetPosition(sf::Vector2f pos)
{
    paddle.setPosition(pos);
    wing1.setPosition(pos);
    wing2.setPosition({ pos.x + width - wingWidth, pos.y });
}

sf::FloatRect Paddle::GetRect() const
{
    return paddle.getGlobalBounds();
}

float Paddle::GetWidth()
{
    return width;
}
