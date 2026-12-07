#include <SFML/Graphics.hpp>
#include <iostream>
#include "ComplexPlane.h"

using namespace std;

int main()
{
    int pixelWidth = static_cast<int>(sf::VideoMode::getDesktopMode().width) / 2;
    int pixelHeight = static_cast<int>(sf::VideoMode::getDesktopMode().height) / 2;

    sf::RenderWindow window(sf::VideoMode(pixelWidth, pixelHeight), "Mandelbrot Set");
    ComplexPlane complexPlane(pixelWidth, pixelHeight);

    sf::Font font;
    if (!font.loadFromFile("arial.ttf"))
    {
        cerr << "Warning: Could not load font file." << endl;
    }

    sf::Text text;
    text.setFont(font);
    text.setCharacterSize(18);
    text.setFillColor(sf::Color::White);
    text.setPosition(10.0f, 10.0f);

    bool stateChanged = true;

    while (window.isOpen())
    {
        sf::Event event;
        while (window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
            {
                window.close();
            }
            else if (event.type == sf::Event::MouseButtonPressed)
            {
                sf::Vector2i clickPos(event.mouseButton.x, event.mouseButton.y);
                if (event.mouseButton.button == sf::Mouse::Left)
                {
                    complexPlane.zoomIn();
                    complexPlane.setCenter(clickPos);
                    stateChanged = true;
                }
                else if (event.mouseButton.button == sf::Mouse::Right)
                {
                    complexPlane.zoomOut();
                    complexPlane.setCenter(clickPos);
                    stateChanged = true;
                }
            }
            else if (event.type == sf::Event::MouseWheelScrolled)
            {
                sf::Vector2i scrollPos(event.mouseWheelScroll.x, event.mouseWheelScroll.y);
                if (event.mouseWheelScroll.delta > 0.0f)
                {
                    complexPlane.zoomIn();
                    complexPlane.setCenter(scrollPos);
                    stateChanged = true;
                }
                else if (event.mouseWheelScroll.delta < 0.0f)
                {
                    complexPlane.zoomOut();
                    complexPlane.setCenter(scrollPos);
                    stateChanged = true;
                }
            }
            else if (event.type == sf::Event::MouseMoved)
            {
                complexPlane.setMouseLocation(sf::Vector2i(event.mouseMove.x, event.mouseMove.y));
            }
        }

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Escape))
        {
            window.close();
        }

        if (stateChanged)
        {
            complexPlane.updateRender();
            complexPlane.loadText(text);
            stateChanged = false;
        }

        window.clear();
        window.draw(complexPlane);
        window.draw(text);
        window.display();
    }

    return 0;
}

