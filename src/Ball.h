#pragma once

#include <SFML/Graphics.hpp>

class Ball
{
public:
    // Constructor
    Ball();

    // Render
    void Render(sf::RenderTarget& target) const;

    // Movement
    void Update(float dt);
    // Sends the ball off in dir at the given speed, in pixels per second
    void Launch(sf::Vector2f dir, float speed);
    void Rebound(sf::Vector2f dir);
    void IncrementSpeed();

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
    static float GetDiameter();

private:
    // Shape
    sf::CircleShape ball;
    static constexpr float radius = 7.0f;

    // Movement
    static constexpr float speedRate = 4.0f;
    static constexpr float maxSpeed = 750.0f;
    sf::Vector2f pos;
    sf::Vector2f prevPos;
    sf::Vector2f dir;
    float speed;

    // Functions
    void NormalizeDir();
};
