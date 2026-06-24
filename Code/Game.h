#ifndef GAME_H
#define GAME_H

#include "Level.h"
#include "Menu.h"

class Game {

	int score;
    int currentLevel;

	RenderWindow window;
	Clock timePassed;
	Music lvlMus;

	Menu menu;
	Level level[4];

public:

	Game(const Texture& bgTexture, const Font& menuFont, Font& levelFont, const Texture& backgroundTexture1, const Texture& backgroundTexture2, const Texture& backgroundTexture3, int healthPoints, const Texture& wallTex1, const Texture& wallTex2, const Texture& wallTex3) : 
        
        window(VideoMode({ 1200, 900 }), "Sonic the Hedgehog-OOP", Style::Close), 
        menu(bgTexture, menuFont, levelFont), 
        level{ Level(1, backgroundTexture1, 100, wallTex1, wallTex2, wallTex3, levelFont),
               Level(2, backgroundTexture2, 100, wallTex1, wallTex2, wallTex3, levelFont),
               Level(3, backgroundTexture3, 100, wallTex1, wallTex2, wallTex3, levelFont),
               Level(4, backgroundTexture3, 100, wallTex1, wallTex2, wallTex3, levelFont) } {

        currentLevel = 0;

        window.setVerticalSyncEnabled(true);
        window.setFramerateLimit(60);

        lvlMus.openFromFile("../Data/labrynth.ogg");
        lvlMus.setVolume(30);
        lvlMus.play();
        lvlMus.setLooping(true);
    }

    void gameLoop() {
        while (window.isOpen()) {
            float deltaTime = timePassed.restart().asSeconds();

            while (auto event = window.pollEvent()) {
                if (event->is<sf::Event::Closed>()) {
                    window.close();
                }

                if (auto* key_event = event->getIf<sf::Event::KeyPressed>()) {
                    if (key_event->code == sf::Keyboard::Key::Escape) {
                        window.close();
                    }
                }

                if (auto* mouse_event = event->getIf<sf::Event::MouseButtonPressed>()) {
                    if (mouse_event->button == sf::Mouse::Button::Left) {
                        auto mousePos = sf::Mouse::getPosition(window);
                        menu.handleClick(sf::Vector2f(mousePos));
                    }
                }
            }

            window.clear();

            // Reflect the OPTIONS mute toggle in the actual music volume.
            lvlMus.setVolume(menu.isMuted() ? 0.f : 30.f);

            if (menu.getLevelClicked()) {
                level[currentLevel].update(window, deltaTime);

                if (!level[currentLevel].getLevelActive()) {
                    currentLevel++;

                    if (currentLevel > 3) {
                        currentLevel = 0;
                        menu.setMenuActive(true);
                        menu.setLevelClicked(false); 
                    }
                }
            }
            else {
                window.setView(window.getDefaultView());    
                menu.display(window);
            }


            window.display();
        }
    }


};

#endif
