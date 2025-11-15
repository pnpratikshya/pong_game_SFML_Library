#include "Bat.h"

using namespace sf;

Bat::Bat(float startX, float startY)
{
    m_Position.x = startX;
    m_Position.y = startY;
    m_Shape.setSize(Vector2f(150, 30));
    m_Shape.setPosition(m_Position);
    m_Shape.setFillColor(Color::Black);
}

void Bat::setSize(float x, float y)
{
    m_Shape.setSize(Vector2f(x, y));
}

FloatRect Bat::getPosition()
{
    return m_Shape.getGlobalBounds();
}

RectangleShape Bat::getShape()
{
    return m_Shape;
}

void Bat::moveLeft()
{
    m_MovingLeft = true;
}

void Bat::stopLeft()
{
    m_MovingLeft = false;
}

void Bat::moveRight()
{
    m_MovingRight = true;
}

void Bat::stopRight()
{
    m_MovingRight = false;
}

void Bat::update(Time dt)
{
    if(m_MovingLeft)
    {
        if(m_Position.x > 0)
        {
            m_Position.x -= m_Speed * dt.asSeconds();
        }
    }
    if(m_MovingRight) 
    {
        if(m_Position.x < 1770)
        {
            m_Position.x += m_Speed * dt.asSeconds();
        }
    }
    m_Shape.setPosition(m_Position);
}