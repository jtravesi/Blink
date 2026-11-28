#pragma once

#include <SFML/Graphics.hpp>

class Ball
{
public:
    // Constructor
    Ball(const sf::Vector2f& startPos, const sf::Vector2f& startDir);

    // Render
    void Render(sf::RenderTarget& target) const;

    // Movement
    void Update(float dt);
    void Rebound(sf::Vector2f dir);
    void IncrementSpeed();
    void Respawn();

    // Logic
    bool Falls(float bottomWalls) const;

    // Collision
    bool DoWallCollisions(const sf::FloatRect& walls);

    // Setters
    void SetPosition(sf::Vector2f pos);
    void SetDirection(sf::Vector2f dir);

    // Getters
    sf::FloatRect GetRect() const;
    // Where the ball was before the last Update
    sf::FloatRect GetPreviousRect() const;
    sf::Vector2f GetPosition() const;
    sf::Vector2f GetDirection() const;
    float GetSpeed() const;

private:
    // Shape
    sf::CircleShape ball;
    static constexpr float radius = 7.0f;

    // Movement
    static constexpr float speedRate = 20.0f;
    static constexpr float startSpeed = 500.0f;
    const sf::Vector2f startPos;
    sf::Vector2f startDir;
    sf::Vector2f pos;
    sf::Vector2f prevPos;
    sf::Vector2f dir;
    float speed;

    // Functions
    void NormalizeDir();
};
