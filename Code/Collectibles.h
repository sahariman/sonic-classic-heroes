#ifndef COLLECTIBLES_H
#define COLLECTIBLES_H

#include "Collectible.h"

class SpecialBoost :public Collectible {

	Texture texture;

public:
	
	SpecialBoost(string type, int x, int y, bool isCollected = false, int points = 0) :Collectible(texture, type, x, y, isCollected, points) {}
	
	bool collect(Player& player) {
		FloatRect playerBounds(player.getSprite().getGlobalBounds());
		FloatRect collectibleBounds(sprite.getGlobalBounds());

		if (collectibleBounds.findIntersection(playerBounds)) {
			isCollected = true;
			// Apply character-specific boosts
			switch (player.getActiveCharacter()) {
			case 0: // Sonic
				player.getMovement().setMaxVelocityX(player.getMovement().getMaxVelocityX() * 1.5f);
				break;
			case 1: // Tails
				player.setFlyTimer(player.getFlyTimer() + 5.0f);
				break;
			case 2: // Knuckles
				player.setInvincibilityTimer(5.0f);
				break;
			}
			return true;
		}
		return false;
	}
	
	void update(RenderWindow& window, float deltaTime) {
		animation.setTexture(&texture);
		animation.setFrameCount(3);
		animation.setSwitchTime(0.06f);
		animation.update(deltaTime);
		if (animation.getTexture()) {
			sprite.setTexture(*animation.getTexture());
			sprite.setTextureRect(animation.getRect());
		}
		window.draw(sprite);
	}
};

class ExtraLives :public Collectible {
	Texture texture;
public:
	ExtraLives(string type, int x, int y, bool isCollected = false, int points = 0) :Collectible(texture, type, x, y, isCollected, points) {
		texture.loadFromFile("../Data/ExtraLife.png");
	}
	bool collect(Player& player) {
		FloatRect playerBounds(player.getSprite().getGlobalBounds());
		FloatRect collectibleBounds(sprite.getGlobalBounds());

		if (collectibleBounds.findIntersection(playerBounds)) {
			isCollected = true;
			return true;
		}
		return false;
	}
	void update(RenderWindow& window, float deltaTime) {
		animation.setTexture(&texture);
		animation.setFrameCount(4);
		animation.setSwitchTime(0.06f);
		animation.update(deltaTime);
		if (animation.getTexture()) {
			sprite.setTexture(*animation.getTexture());
			sprite.setTextureRect(animation.getRect());
		}
		window.draw(sprite);
	}
};

class Rings :public Collectible {
	Texture texture;
public:
	Rings(string type, int x, int y, bool isCollected = false, int points = 0)
		:Collectible(texture, type, x, y, isCollected, points) {
		texture.loadFromFile("../Data/ring.png");
	}
	bool collect(Player& player) {
		FloatRect playerBounds(player.getSprite().getGlobalBounds());
		FloatRect collectibleBounds(sprite.getGlobalBounds());

		if (collectibleBounds.findIntersection(playerBounds)) {
			isCollected = true; 
			return true;
		}
		return false;
	}

	void update(RenderWindow& window, float deltaTime) {
		animation.setTexture(&texture);
		animation.setFrameCount(4);
		animation.setSwitchTime(0.06f);
		animation.update(deltaTime);
		if (animation.getTexture()) {
			sprite.setTexture(*animation.getTexture());
			sprite.setTextureRect(animation.getRect());
		}
		window.draw(sprite);
	}
};

#endif // !COLLECTIBLES_H

