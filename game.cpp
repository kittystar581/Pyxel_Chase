#include <SFML/Graphics.hpp>
#include <iostream>
#include <cstdlib>
#include <ctime>

int main() {
    sf::RenderWindow window(sf::VideoMode(800, 800), "game");
    window.setFramerateLimit(60); // stop the loop pinning a CPU core

    srand(static_cast<unsigned>(time(nullptr))); // seed RNG so spawns vary per run

    float speed = 500.f; // pixels per second (was per-frame; now frame-rate independent)

    //---------pl-----------
    sf::Texture tex_pl;
    if (!tex_pl.loadFromFile("tmps/pl.png")) {
        std::cerr << "failed to load tmps/pl.png (run from the repo root)\n";
        return 1;
    }
    sf::Sprite pl(tex_pl);
    pl.setPosition(400, 400);
    //---------------------

    //--------pol---------
    sf::Texture tex_pol;
    if (!tex_pol.loadFromFile("tmps/pol.png")) {
        std::cerr << "failed to load tmps/pol.png (run from the repo root)\n";
        return 1;
    }
    sf::Sprite pol(tex_pol);
    pol.setPosition(260, 172);
    //----------------------
    int point = 0;

    sf::Text txt;
    sf::Font font;
    if (!font.loadFromFile("tmps/font.otf")) {
        std::cerr << "failed to load tmps/font.otf (run from the repo root)\n";
        return 1;
    }
    txt.setFont(font);
    txt.setFillColor(sf::Color::Black);
    txt.setString("Point:" + std::to_string(point));

    const sf::Vector2u win = window.getSize();
    sf::Clock clock;

    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                window.close();
            }
        }

        float dt = clock.restart().asSeconds(); // seconds since last frame
        float step = speed * dt;

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::W)) pl.move(0, -step);
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::S)) pl.move(0,  step);
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::A)) pl.move(-step, 0);
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::D)) pl.move( step, 0);

        // Wrap the player around the edges (off one side -> in from the opposite side).
        {
            sf::FloatRect b = pl.getGlobalBounds();
            sf::Vector2f p = pl.getPosition();
            if (b.left > win.x)            p.x = -b.width;      // off right  -> enter left
            if (b.left + b.width < 0)      p.x = win.x;         // off left   -> enter right
            if (b.top  > win.y)            p.y = -b.height;     // off bottom -> enter top
            if (b.top  + b.height < 0)     p.y = win.y;         // off top    -> enter bottom
            pl.setPosition(p);
        }

        // Collision check runs EVERY frame (no longer nested under the D key).
        if (pl.getGlobalBounds().intersects(pol.getGlobalBounds())) {
            point++;
            speed += 20.f; // difficulty ramp that actually applies
            sf::FloatRect pb = pol.getGlobalBounds();
            int max_x = static_cast<int>(win.x - pb.width);
            int max_y = static_cast<int>(win.y - pb.height);
            pol.setPosition(rand() % (max_x > 0 ? max_x : 1),
                            rand() % (max_y > 0 ? max_y : 1));
            txt.setString("Point:" + std::to_string(point));
        }

        window.clear(sf::Color::Green);
        window.draw(pl);
        window.draw(pol);
        window.draw(txt);
        window.display();
    }
    return 0;
}
