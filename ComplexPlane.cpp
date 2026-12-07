#include "ComplexPlane.h"
#include <algorithm>
#include <cmath>
#include <complex>
#include <sstream>
#include <thread>
#include <vector>

using namespace std;

size_t computeEscapeIterations(sf::Vector2f coord);
sf::Color mapCustomPaletteColor(size_t count);
sf::Vector2f convertPixelToComplex(sf::Vector2i pixel, sf::Vector2i pixelSize, sf::Vector2f center, sf::Vector2f planeSize);
sf::Vector2f computeZoomedPlaneSize(int zoomCount, float aspectRatio);
string formatPlaneHudText(sf::Vector2f center, sf::Vector2f cursor);
void renderRowBand(int startRow, int endRow, sf::Vector2i pixelSize, sf::Vector2f center,
    sf::Vector2f planeSize, sf::VertexArray& vertexArray);

ComplexPlane::ComplexPlane(int pixelWidth, int pixelHeight)
{
    m_pixel_size = sf::Vector2i(pixelWidth, pixelHeight);
    m_aspectRatio = static_cast<float>(pixelHeight) / static_cast<float>(pixelWidth);
    m_plane_center = sf::Vector2f(0.0f, 0.0f);
    m_plane_size = sf::Vector2f(BASE_WIDTH, BASE_HEIGHT * m_aspectRatio);
    m_zoomCount = 0;
    m_state = State::CALCULATING;
    m_mouseLocation = sf::Vector2f(0.0f, 0.0f);

    m_vArray.setPrimitiveType(sf::Points);
    m_vArray.resize(static_cast<size_t>(pixelWidth) * static_cast<size_t>(pixelHeight));
}

void ComplexPlane::draw(sf::RenderTarget& target, sf::RenderStates states) const
{
    target.draw(m_vArray, states);
}

void ComplexPlane::zoomIn()
{
    m_zoomCount++;
    m_plane_size = computeZoomedPlaneSize(m_zoomCount, m_aspectRatio);
    m_state = State::CALCULATING;
}

void ComplexPlane::zoomOut()
{
    m_zoomCount--;
    m_plane_size = computeZoomedPlaneSize(m_zoomCount, m_aspectRatio);
    m_state = State::CALCULATING;
}

void ComplexPlane::setCenter(sf::Vector2i mousePixel)
{
    m_plane_center = mapPixelToCoords(mousePixel);
    m_state = State::CALCULATING;
}

void ComplexPlane::setMouseLocation(sf::Vector2i mousePixel)
{
    m_mouseLocation = mapPixelToCoords(mousePixel);
}

void ComplexPlane::loadText(sf::Text& text)
{
    text.setString(formatPlaneHudText(m_plane_center, m_mouseLocation));
}

void ComplexPlane::updateRender()
{
    if (m_state != State::CALCULATING)
    {
        return;
    }

    const int height = m_pixel_size.y;
    const int width = m_pixel_size.x;
    if (height <= 0 || width <= 0)
    {
        m_state = State::DISPLAYING;
        return;
    }

    unsigned int hwThreads = thread::hardware_concurrency();
    if (hwThreads == 0)
    {
        hwThreads = 4;
    }
    const int numThreads = static_cast<int>(min<unsigned int>(hwThreads, static_cast<unsigned int>(height)));

    vector<thread> workers;
    workers.reserve(static_cast<size_t>(numThreads));

    const int baseRows = height / numThreads;
    const int extraRows = height % numThreads;
    int currentRow = 0;

    for (int t = 0; t < numThreads; ++t)
    {
        const int bandHeight = baseRows + (t < extraRows ? 1 : 0);
        const int startRow = currentRow;
        const int endRow = startRow + bandHeight;
        currentRow = endRow;

        workers.emplace_back(
            renderRowBand,
            startRow,
            endRow,
            m_pixel_size,
            m_plane_center,
            m_plane_size,
            ref(m_vArray)
        );
    }

    for (thread& worker : workers)
    {
        if (worker.joinable())
        {
            worker.join();
        }
    }

    m_state = State::DISPLAYING;
}

size_t ComplexPlane::countIterations(sf::Vector2f coord)
{
    return computeEscapeIterations(coord);
}

void ComplexPlane::iterationsToRGB(size_t count, sf::Uint8& r, sf::Uint8& g, sf::Uint8& b)
{
    sf::Color color = mapCustomPaletteColor(count);
    r = color.r;
    g = color.g;
    b = color.b;
}

sf::Vector2f ComplexPlane::mapPixelToCoords(sf::Vector2i mousePixel)
{
    return convertPixelToComplex(mousePixel, m_pixel_size, m_plane_center, m_plane_size);
}

void renderRowBand(int startRow, int endRow, sf::Vector2i pixelSize, sf::Vector2f center,
    sf::Vector2f planeSize, sf::VertexArray& vertexArray)
{
    for (int i = startRow; i < endRow; ++i)
    {
        for (int j = 0; j < pixelSize.x; ++j)
        {
            const int index = j + i * pixelSize.x;
            vertexArray[index].position = sf::Vector2f(static_cast<float>(j), static_cast<float>(i));

            const sf::Vector2f coord = convertPixelToComplex(sf::Vector2i(j, i), pixelSize, center, planeSize);
            const size_t count = computeEscapeIterations(coord);
            const sf::Color color = mapCustomPaletteColor(count);

            vertexArray[index].color = color;
        }
    }
}

size_t computeEscapeIterations(sf::Vector2f coord)
{
    complex<double> c(static_cast<double>(coord.x), static_cast<double>(coord.y));
    complex<double> z = c;
    size_t iterations = 0;

    while (abs(z) <= 2.0 && iterations < MAX_ITER)
    {
        z = z * z + c;
        iterations++;
    }

    return iterations;
}

sf::Color mapCustomPaletteColor(size_t count)
{
    if (count >= MAX_ITER)
    {
        return sf::Color(0, 0, 0);
    }

    float ratio = static_cast<float>(count) / static_cast<float>(MAX_ITER);
    int region = min(4, static_cast<int>(ratio * 5.0f));
    sf::Uint8 slide = static_cast<sf::Uint8>((count * 255) / MAX_ITER);

    switch (region)
    {
    case 0: 
        return sf::Color(
            static_cast<sf::Uint8>(50 + (slide / 3)),
            0,
            static_cast<sf::Uint8>(40 + (slide / 2))
        );
    case 1:
        return sf::Color(
            0,
            static_cast<sf::Uint8>(180 + (slide / 3)),
            static_cast<sf::Uint8>(190 + (slide / 4))
        );
    case 2: 
        return sf::Color(
            0,
            static_cast<sf::Uint8>(190 + (slide / 4)),
            static_cast<sf::Uint8>(60 + (slide / 5))
        );
    case 3: 
        return sf::Color(
            static_cast<sf::Uint8>(230 + (slide / 6)),
            static_cast<sf::Uint8>(220 + (slide / 6)),
            0
        );
    case 4: 
    default:
        return sf::Color(
            static_cast<sf::Uint8>(210 + (slide / 6)),
            static_cast<sf::Uint8>(slide / 5),
            0
        );
    }
}

sf::Vector2f convertPixelToComplex(sf::Vector2i pixel, sf::Vector2i pixelSize, sf::Vector2f center, sf::Vector2f planeSize)
{
    float normX = static_cast<float>(pixel.x) / static_cast<float>(pixelSize.x);
    float normY = 1.0f - (static_cast<float>(pixel.y) / static_cast<float>(pixelSize.y));

    float real = (center.x - planeSize.x / 2.0f) + normX * planeSize.x;
    float imag = (center.y - planeSize.y / 2.0f) + normY * planeSize.y;

    return sf::Vector2f(real, imag);
}

sf::Vector2f computeZoomedPlaneSize(int zoomCount, float aspectRatio)
{
    float zoomFactor = pow(BASE_ZOOM, static_cast<float>(zoomCount));
    return sf::Vector2f(BASE_WIDTH * zoomFactor, BASE_HEIGHT * aspectRatio * zoomFactor);
}

string formatPlaneHudText(sf::Vector2f center, sf::Vector2f cursor)
{
    ostringstream out;
    out << "Mandelbrot Set\n"
        << "Center: (" << center.x << "," << center.y << ")\n"
        << "Cursor: (" << cursor.x << "," << cursor.y << ")\n";
    return out.str();
}
