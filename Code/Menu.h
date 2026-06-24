#ifndef MENU_H
#define MENU_H

#include "GameObject.h"

class Menu {

	const Texture& backgroundTexture;
	Sprite backgroundSprite;

	const Font& menuFont;
	const Font& levelFont;
	Text menuText;
	Text levelText[4];

	bool levelClicked;
	bool menuActive;
	bool muted;

public:

	Menu(const Texture& bgTexture, const Font& menuFont, const Font& levelFont) :backgroundTexture(bgTexture), backgroundSprite(backgroundTexture), menuFont(menuFont), menuText(menuFont), levelFont(levelFont), levelText{ Text(levelFont), Text(levelFont), Text(levelFont), Text(levelFont) } {

		backgroundSprite.setScale({ 1.11, 1.5 });
		backgroundSprite.setPosition({ 0, 0 });
		menuText.setPosition({ 200, 250 });

		for (int i = 0;i < 4;i++) {
			levelText[i].setCharacterSize(50);
			levelText[i].setFillColor(Color(0,0,200));
			levelText[i].setStyle(sf::Text::Bold);
		}

		float i = 1;
		levelText[0].setPosition({ 460, 350 + i * 55 });
		i++;
		levelText[1].setPosition({ 462.5, 350 + i * 55 });
		i++;
		levelText[2].setPosition({ 480, 350 + i * 55 });
		i++;
		levelText[3].setPosition({ 510, 350 + i * 55 });

		menuText.setString("SONIC: CLASSIC HEROES");
		menuText.setCharacterSize(55);
		menuText.setFillColor(Color(50, 50, 50));

		levelText[0].setString("NEW GAME");
		levelText[1].setString("CONTINUE");
		levelText[2].setString("OPTIONS: SOUND ON");
		levelText[3].setString("STATS");

		levelClicked = false;
		menuActive = true;
		muted = false;
	}

	void display(RenderWindow& window) {
		if (menuActive) {
			window.draw(backgroundSprite);
			window.draw(menuText);
			for (int i = 0;i < 4;i++) {
				window.draw(levelText[i]);
			}
		}
	}
	
	void setLevelClicked(bool levelClicked) {
		this->levelClicked = levelClicked;
	}
	bool getLevelClicked() {
		return levelClicked;
	}

	void setMenuActive(bool menuActive) {
		this->menuActive = menuActive;
	}
	bool getMenuActive() {
		return menuActive;
	}

	// Checks every menu button against a click position and performs the
	// matching action. Previously only button 0 ("NEW GAME") was wired up.
	void handleClick(sf::Vector2f mousePos) {
		if (!menuActive) return;

		for (int i = 0; i < 4; i++) {
			if (levelText[i].getGlobalBounds().contains(mousePos)) {
				switch (i) {
				case 0: // NEW GAME
					levelClicked = true;
					menuActive = false;
					break;
				case 1: // CONTINUE - no save system implemented yet
					break;
				case 2: // OPTIONS - toggle music/sound on/off
					toggleMute();
					break;
				case 3: // STATS - not implemented yet
					break;
				}
				return;
			}
		}
	}

	void toggleMute() {
		muted = !muted;
		levelText[2].setString(muted ? "OPTIONS: SOUND OFF" : "OPTIONS: SOUND ON");
	}

	bool isMuted() {
		return muted;
	}
};
#endif