#include "ckgraphics.h"

int main()
{
    ckengine::Graphics graphics;

    if (!graphics.create(800, 600, "Cookie Engine"))
        return 1;

    sf::Event event;

    while (graphics.is_open())
    {
        while (graphics.poll_event(event))
        {
            if (event.type == sf::Event::Closed)
                graphics.close();
        }

        graphics.clear(sf::Color(30, 30, 40));
        graphics.draw_rectangle(100.0f, 100.0f, 200.0f, 120.0f, sf::Color::Red);
        graphics.draw_circle(420.0f, 180.0f, 60.0f, sf::Color::Green);
        graphics.draw_line(100.0f, 350.0f, 700.0f, 350.0f, 4.0f, sf::Color::White);
        graphics.display();
    }

    return 0;
}
