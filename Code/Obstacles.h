#ifndef OBSTACLES_H
#define OBSTACLES_H

#include "Obstacle.h"

class Spikes :public Obstacle{

	Texture texture;

public:
	Spikes(string type, bool collided, int x, int y) :Obstacle(texture, type, collided, x, y){
		texture.loadFromFile("../Data/spike.png");
	}
	
	bool collide(Player& player) {
		const sf::FloatRect& spikeBounds = sprite.getGlobalBounds();
		const sf::FloatRect& playerBounds = player.getSprite().getGlobalBounds();

		if (spikeBounds.findIntersection(playerBounds) &&  
			(playerBounds.position.y + playerBounds.size.y) <= (spikeBounds.position.y + 20.f) &&  // Check if player is below the spike
			player.getMovement().getVelocityY() > 0.f)  
		{
			collided = true;
			return true;
		}
		return false;
	}

	void update(RenderWindow& window, float deltaTime) {
		animation.setTexture(&texture);
		animation.setFrameCount(1);
		animation.setSwitchTime(0.0f);
		animation.update(deltaTime);
		if (animation.getTexture()) {
			sprite.setTexture(*animation.getTexture());
			sprite.setTextureRect(animation.getRect());
		}
		window.draw(sprite);
	}
};

#endif
