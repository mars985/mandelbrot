#include <SFML/Graphics.hpp>
#include <complex>
#include <iostream>
#include <algorithm>

using namespace std;
using namespace std::complex_literals;

class Mandelbrot
{
public:
    Mandelbrot(unsigned int width, unsigned int height);

    void generateSet();
    void draw(sf::RenderWindow &window);

private:
    double diverges(std::complex<double> c, int maxIterations);
    sf::Color mapColor(double res, int maxIterations);

    sf::Image image;
    sf::Texture texture;

    unsigned int width, height;
    double threshold = 2;
    double thresholdSquared = threshold * threshold;
};

Mandelbrot::Mandelbrot(unsigned int width, unsigned int height)
    : width(width), height(height)
{
    image.resize({width, height}, sf::Color::Black);
}

void Mandelbrot::generateSet()
{
    int maxIterations = 50;

    // Mandelbrot viewing window
    double minReal = -3.0;
    double maxReal = 2.0;
    double range = (maxReal - minReal) * ((double)height / width);
    double minImag = -range / 2;
    double maxImag = range / 2;

    for (unsigned int x = 0; x < width; x++)
    {
        for (unsigned int y = 0; y < height; y++)
        {
            double real = minReal + (x / (double)width) * (maxReal - minReal);
            double imag = maxImag - (y / (double)height) * (maxImag - minImag);
            complex<double> c(real, imag);

            double res = diverges(c, maxIterations);
            sf::Color col = mapColor(res, maxIterations);
            image.setPixel({x, y}, col);
        }
    }
    if (!texture.loadFromImage(image))
    {
        cerr << "Failed to load texture from image\n";
    }
}

double Mandelbrot::diverges(complex<double> c, int maxIterations)
{
    complex<double> z = 0;

    for (int i = 0; i < maxIterations; i++)
    {
        z = z * z + c;

        if (norm(z) > thresholdSquared)
        {
            double smooth = i + 1 - log(log(abs(z))) / log(2);
            return smooth;
        }
    }

    return -1;
}

sf::Color Mandelbrot::mapColor(double res, int maxIterations)
{
    if (res == -1)
        return sf::Color::Black;

    double t = (double)res / maxIterations;
    t = clamp(t, 0.0, 1.0);

    int r = (int)(9 * (1 - t) * t * t * t * 255);
    int g = (int)(15 * (1 - t) * (1 - t) * t * t * 255);
    int b = (int)(8.5 * (1 - t) * (1 - t) * (1 - t) * t * 255);

    return sf::Color(r, g, b);
}

void Mandelbrot::draw(sf::RenderWindow &window)
{
    sf::Sprite sprite(texture);
    window.draw(sprite);
}