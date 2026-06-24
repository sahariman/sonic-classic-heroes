#ifndef GAMEOBJECT_H
#define GAMEOBJECT_H

#include "Animation.h"

using namespace std;
using namespace sf;

class GameObject {

protected:

		float positionX;
		float positionY;

		const Texture& texture;

		Sprite sprite;

		Animation animation;
		
public:

	GameObject(float x, float y, const Texture& t)
		: positionX(x), positionY(y), texture(t), sprite(texture) 
	{
		sprite.setScale({ 2.5,2.5 });
	};

	void setPositionX(float x) {
		positionX = x;
		sprite.setPosition({ positionX, positionY });
	}
	void setPositionY(float y) {
		positionY = y;
		sprite.setPosition({ positionX, positionY });
	}
	void setPosition() {
		sprite.setPosition({ positionX, positionY });
	}
	float getPositionX() const {
		return positionX;
	}
	float getPositionY() const {
		return positionY;
	}
	Sprite getSprite() {
		return sprite;
	}
	FloatRect getBounds() {
		return sprite.getGlobalBounds();
	}
	void draw(RenderWindow& window) {
		window.draw(sprite);
	}
};

#endif
