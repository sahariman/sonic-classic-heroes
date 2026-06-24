#ifndef PROJECTILE_H
#define PROJECTILE_H

#include "GameObject.h"

class Projectiles :public GameObject {

	float speed;
	int direction;
	bool active;
	int width;
	int height;

public:
	Projectiles(Texture& texture, float speed, float x, float y, bool active, int width, int height, int direction = 1) :GameObject(x, y, texture), speed(speed), active(active), direction(direction) {
		this->width = width;
		this->height = height;
		sprite.setScale({0.9, 0.9});
		animation = Animation(&texture, 1, 0.0f);
	}
	int getHeight() {
		return height;
	}
	int getWidth() {
		return width;
	}
	void setSpeed(float s) {
		speed = s;
	}
	void setDirection(int d) {
		direction = d;
	}
	float getSpeed() {
		return speed;
	}
	int getDirection() {
		return direction;
	}
	void moveProjectile(float deltaTime) {
		float distance = speed * direction * deltaTime;
		setPositionX(getPositionX() + distance);

	}
};

#endif
