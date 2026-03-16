#include <SFML/Graphics.hpp>
#include <complex>
#include <iostream>
#include "Mandelbrot.cpp"

int main()
{
    const unsigned int W = 1700, H = 900;
    Mandelbrot mandel(W, H);
    mandel.generateSet();

    sf::RenderWindow window(sf::VideoMode({W, H}), "mandelbrot", sf::State::Windowed);
    while (window.isOpen())
    {
        while (const auto event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
            {
                window.close();
            }
            else if (const auto *keyPressed = event->getIf<sf::Event::KeyPressed>())
            {
                if (keyPressed->code == sf::Keyboard::Key::Escape)
                {
                    window.close();
                }
            }
        }

        window.clear();
        mandel.draw(window);
        window.display();
    }
    return 0;
}