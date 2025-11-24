#include "IPlugin.hpp"
#include <SFML/Graphics.hpp>
#include <iostream>

class SFMLPlugin : public IGraphicPlugin {
    public:
        void hello() override {
            std::cout << "Hello from SFML Plugin!" << std::endl;
        }

        void initWindow() override {
            sf::RenderWindow window(sf::VideoMode(800, 600), "SFML Window");
            sf::Font font;
            if (!font.loadFromFile("./font/arial.ttf")) {
                std::cerr << "Error loading font!" << std::endl;
                return;
            }

            sf::Text text("SFML Window Initialized!", font, 30);
            text.setFillColor(sf::Color::White);
            text.setPosition(200.f, 250.f);

            while (window.isOpen()) {
                sf::Event event;
                while (window.pollEvent(event)) {
                    if (event.type == sf::Event::Closed)
                        window.close();
                }

                window.clear();
                window.draw(text);
                window.display();
            }
        }
};

extern "C" IPlugin* createInstance()
{
    return new SFMLPlugin();
}
