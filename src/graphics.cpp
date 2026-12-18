#include "ckgraphics.h"

#include <cmath>

namespace ckengine
{
    Graphics::Graphics()
    {
    }

    Graphics::~Graphics()
    {
        close();
    }

    bool Graphics::create(unsigned int width, unsigned int height, const std::string &title)
    {
        if (width == 0 || height == 0)
            return false;

        close();
        m_window.create(sf::VideoMode(width, height), title);
        m_window.setVerticalSyncEnabled(true);

        return m_window.isOpen();
    }

    void Graphics::close()
    {
        if (m_window.isOpen())
            m_window.close();
    }

    bool Graphics::is_open() const
    {
        return m_window.isOpen();
    }

    bool Graphics::poll_event(sf::Event &event)
    {
        return m_window.pollEvent(event);
    }

    void Graphics::clear(const sf::Color &color)
    {
        if (m_window.isOpen())
            m_window.clear(color);
    }

    void Graphics::display()
    {
        if (m_window.isOpen())
            m_window.display();
    }

    void Graphics::draw_rectangle(float x, float y, float width, float height, const sf::Color &color)
    {
        if (!m_window.isOpen())
            return;

        sf::RectangleShape shape(sf::Vector2f(width, height));
        shape.setPosition(x, y);
        shape.setFillColor(color);
        m_window.draw(shape);
    }

    void Graphics::draw_circle(float x, float y, float radius, const sf::Color &color)
    {
        if (!m_window.isOpen() || radius <= 0.0f)
            return;

        sf::CircleShape shape(radius);
        shape.setPosition(x, y);
        shape.setFillColor(color);
        m_window.draw(shape);
    }

    void Graphics::draw_line(float x1, float y1, float x2, float y2, float thickness, const sf::Color &color)
    {
        if (!m_window.isOpen() || thickness <= 0.0f)
            return;

        const float dx = x2 - x1;
        const float dy = y2 - y1;
        const float length = std::sqrt(dx * dx + dy * dy);

        if (length == 0.0f)
            return;

        sf::RectangleShape line(sf::Vector2f(length, thickness));
        line.setPosition(x1, y1);
        line.setRotation(std::atan2(dy, dx) * 180.0f / 3.14159265358979323846f);
        line.setFillColor(color);
        m_window.draw(line);
    }

    void Graphics::draw_text(const std::string &text, const sf::Font &font, float x, float y,
                             unsigned int size, const sf::Color &color)
    {
        if (!m_window.isOpen())
            return;

        sf::Text drawable(text, font, size);
        drawable.setPosition(x, y);
        drawable.setFillColor(color);
        m_window.draw(drawable);
    }

    sf::RenderWindow &Graphics::window()
    {
        return m_window;
    }
}
