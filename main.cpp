#include <SFML/Graphics.hpp>
#include <iostream>
#include <sstream>
#include "Bat.h"
#include "Ball.h"

using namespace sf;
using namespace std;

int main()
{
    VideoMode vm(1920, 1080);
    RenderWindow window(vm, "Pong");

    View view(FloatRect(0, 0, 1920, 1080));
    window.setView(view);

    Texture textureBackground;
    textureBackground.loadFromFile("graphics/background.jpg");

    Sprite spriteBackground;
    spriteBackground.setTexture(textureBackground);
    spriteBackground.setPosition(0, 0);
    spriteBackground.setScale(3, 3);

    int score = 0;
    int lives = 3;

    Bat bat(960.0f - 50, 1060.0f);
    float initialBatWidth = bat.getShape().getSize().x;
    bool batShrinking = false;
    sf::Clock batShrinkTimer;
    sf::Time batShrinkDuration = sf::seconds(2.0f);

    Ball ball(960.0f - 5, 540.0f - 5);

    sf::Clock bombSpawnTimer;
    sf::Time bombSpawnInterval = sf::seconds(5.0f);
    bool bombActive = false; 

    Clock clock;

    Text hud;
    Font font;
    font.loadFromFile("fonts/KOMIKAP_.ttf");
    hud.setFont(font);
    hud.setCharacterSize(30);
    hud.setFillColor(Color::White);
    hud.setPosition(20, 20);

    while (window.isOpen())
    {
        Event event;

        while (window.pollEvent(event))
        {
            if (event.type == Event::Closed)
            {
                window.close();
            }
            if (Keyboard::isKeyPressed(Keyboard::Escape) || event.Closed)
            {
                window.close();
            }
        }

        if (Keyboard::isKeyPressed(Keyboard::Left))
        {
            bat.moveLeft();
        }
        else
        {
            bat.stopLeft();
        }

        if (Keyboard::isKeyPressed(Keyboard::Right))
        {
            bat.moveRight();
        }
        else
        {
            bat.stopRight();
        }

        Time dt = clock.restart();
        bat.update(dt);
        ball.update(dt);

        if (batShrinking)
        {
            if (batShrinkTimer.getElapsedTime() >= batShrinkDuration)
            {
                bat.setSize(initialBatWidth, bat.getShape().getSize().y);
                batShrinking = false;
            }
        }

        stringstream ss;
        ss << "Score: " << score << " Lives: " << lives;
        hud.setString(ss.str());

        if (ball.getPosition().left < 0 || ball.getPosition().left + ball.getPosition().width > 1920.0f)
        {
            ball.reboundSides();
        }

        if (ball.getPosition().top + ball.getPosition().height > 1080.0f)
        {
            ball.reboundBottom();
            lives--;
        }

        if (ball.getPosition().intersects(bat.getPosition()))
        {
            ball.reboundBatOrTop();
            score++;
        }

        if (ball.getPosition().top < 0)
        {
            ball.reboundBatOrTop();
        }

        if (lives < 1)
        {
            ss.str(""); 
            ss << "Game Over";
            hud.setString(ss.str());
            window.draw(spriteBackground);
            window.draw(hud);
            window.display();
            sleep(seconds(3)); 
            window.close();
        }
        else
        {
            window.clear();
            window.draw(spriteBackground);
            window.draw(bat.getShape());
            window.draw(ball.getShape());
            window.draw(hud);
            window.display();
        }
    }

    return 0;
}