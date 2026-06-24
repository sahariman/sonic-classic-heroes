#ifndef CHARACTER_H
#define CHARACTER_H

#include "GameObject.h"
#include "Movement.h"
#include "Animation.h"

using namespace std;
using namespace sf;

class Character :public GameObject {

protected:

	bool onGround;
	int direction;
	string name;
	Movement movement;

public:

	Character(float x, float y, Texture& texture, const string& name, bool onGround = true, int direction = 1) :GameObject(x, y, texture), name(name), onGround(onGround), direction(direction) {
		sprite.setScale({ 2.5, 2.5 });
		animation = Animation(&texture, 1, 0.0f);
	}

	void setOnGround(bool onGround) {
		this->onGround = onGround;
	}
	bool getOnGround() const {
		return onGround;
	}

	void setName(const string& name) {
		this->name = name;
	}
	string getName() const {
		return name;
	}

	void setDirection(int direction) {
		this->direction = direction;
	}
	int getDirection() const {
		return direction;
	}

	Movement getMovement()const {
		return movement;
	}

	void setAnimation(Animation animation) {
		this->animation = animation;
	}
	Animation getAnimation() {
		return animation;
	}

	virtual void move(float deltaTime) {
		float distance = movement.getMaxVelocityX() * deltaTime * direction;
		setPositionX(getPositionX() + distance);
	}

	virtual void update(RenderWindow& window, float deltaTime, char** lvl, int height, int width) {
		move(deltaTime);
	}

};

#endif // !CHARACTER.H





