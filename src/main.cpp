#include<SFML/Graphics.hpp>
#include <optional>

int main() {
    // SFML 3.x uses sf::VideoMode({width, height})
    sf::RenderWindow window(sf::VideoMode({800, 600}), "Tower Defense OOP");

    // Let's create a "Tower" placeholder (a green square)
    sf::RectangleShape tower({50.f, 50.f});
    tower.setFillColor(sf::Color::Green);
    tower.setPosition({375.f, 275.f});

    while (window.isOpen()) {
        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }
        }

        window.clear(sf::Color::Black);
        window.draw(tower);
        window.display();
    }

    return 0;
}