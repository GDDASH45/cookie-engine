#ifndef CKGRAPHICS_H
#define CKGRAPHICS_H

#include <SFML/Graphics.hpp>

#include <string>

namespace ckengine
{
    class Graphics
    {
    public:
        Graphics();
        ~Graphics();

        Graphics(const Graphics &) = delete;
        Graphics &operator=(const Graphics &) = delete;

        bool create(unsigned int width, unsigned int height, const std::string &title);
        void close();

        bool is_open() const;
        bool poll_event(sf::Event &event);

        void clear(const sf::Color &color = sf::Color::Black);
        void display();

        void draw_rectangle(float x, float y, float width, float height, const sf::Color &color);
        void draw_circle(float x, float y, float radius, const sf::Color &color);
        void draw_line(float x1, float y1, float x2, float y2, float thickness, const sf::Color &color);
        void draw_text(const std::string &text, const sf::Font &font, float x, float y,
                       unsigned int size, const sf::Color &color = sf::Color::White);

        sf::RenderWindow &window();

    private:
        sf::RenderWindow m_window;
    };
}

#endif
