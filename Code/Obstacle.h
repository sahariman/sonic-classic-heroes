#ifndef OBSTACLE_H
#define OBSTACLE_H

#include "Player.h"

class Obstacle :public GameObject{
	string type;
protected:
	bool collided;

public:
	Obstacle(Texture& texture, string type, bool collided, int x, int y) : GameObject(x, y, texture), type(type), collided(collided){
		animation = Animation(&texture, 1, 0.0f);
	}
	void setType(string type) {
		this->type = type;
	}
	string getType() {
		return type;
	}
	virtual bool collide(Player& player) = 0;
	
};

#endif
