// Include important C++ libraries here
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <iostream>
#include <sstream>
#include <vector>
#include <cstdlib>
#include <ctime>

// Make the code easier to type with "using namespace"
using namespace sf;
using namespace std;

int main()
{
	srand(static_cast<unsigned int>(time(0)));

	// Create a video mode object
	VideoMode vm(1920, 1080);
	// Create and open a window for the game
	RenderWindow window(vm, "Chaos Game!!", Style::Default);

	vector<Vector2f> vertices;
	vector<Vector2f> points;

	Font font;
	if (!font.loadFromFile("Arial.ttf"))
	{
		if (!font.loadFromFile("/usr/share/fonts/truetype/dejavu/Arial.ttf"))
		{
			cout << "Error" << endl;
		}
	}

	Text instructions;
	instructions.setFont(font);
	instructions.setCharacterSize(26.7);
	instructions.setFillColor(Color::White);
	instructions.setPosition(30, 30);
	instructions.setString("Click 3 points on the screen to draw a triangle.");

	while (window.isOpen())
	{
		/*
		****************************************
		Handle the players input
		****************************************
		*/
		Event event;
		while (window.pollEvent(event))
		{
			if (event.type == Event::Closed)
			{
				// Quit the game when the window is closed
				window.close();
			}
			if (event.type == sf::Event::MouseButtonPressed)
			{
				if (event.mouseButton.button == sf::Mouse::Left)
				{
					cout << "the left button was pressed" << endl;
					cout << "mouse x: " << event.mouseButton.x << endl;
					cout << "mouse y: " << event.mouseButton.y << endl;

					if (vertices.size() < 3)
					{
						vertices.push_back(Vector2f(event.mouseButton.x, event.mouseButton.y));
						if (vertices.size() == 3)
						{
							instructions.setString("Click a 4th point to start the Chaos Game!");
						}
					}
					else if (points.size() == 0)
					{
						points.push_back(Vector2f(event.mouseButton.x, event.mouseButton.y));
						instructions.setString("Drawing Triangle... Quit == ESC ");
					}
				}
			}
		}
		if (Keyboard::isKeyPressed(Keyboard::Escape))
		{
			window.close();
		}

		/*
		****************************************
		Update
		****************************************
		*/
		if (points.size() > 0)
		{
			const int Points_pf = 165;
			for (int i = 0; i < Points_pf; i++)
			{
				int rand_vert = rand() % 3;
				Vector2f vertex = vertices[rand_vert];
				Vector2f lastPoint = points.back();

				float midX = (vertex.x + lastPoint.x) / 2.0;
				float midY = (vertex.y + lastPoint.y) / 2.0;

				points.push_back(Vector2f(midX, midY));
			}
		}

		/*
		****************************************
		Draw
		****************************************
		*/
		window.clear();

		for (size_t i = 0; i < vertices.size(); i++)
		{
			RectangleShape rect(Vector2f(10, 10));
			rect.setPosition(Vector2f(vertices[i].x, vertices[i].y));
			rect.setFillColor(Color::Blue);
			window.draw(rect);
		}

		for (size_t i = 0; i < points.size(); i++)
		{
			RectangleShape pointRect(Vector2f(1, 1));
			pointRect.setPosition(points[i]);
			pointRect.setFillColor(Color::Cyan);
			window.draw(pointRect);
		}

		window.draw(instructions);
		window.display();
	}

	return 0;
}