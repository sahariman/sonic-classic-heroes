#ifndef COLLECTIBLE_H
#define COLLECTIBLE_H

#include "Player.h"

class Collectible :public GameObject {

	string type;

protected:

	bool isCollected;
	int noOfPoints;

public:
	
	Collectible(Texture& texture, string type, int x, int y, bool collected = false, int points = 0) :GameObject(x, y, texture){
		this->type = type;
		isCollected = collected;
		noOfPoints = points;
		animation = Animation(&texture, 1, 0.0f);
	}
	
	void setType(string type) {
		this->type = type;
	}
	
	string getType() {
		return type;
	}
	
	bool getIsCollected() {
		return isCollected;
	}
	
	virtual bool collect(Player& player) = 0;
	virtual void update(RenderWindow& window, float deltaTime) = 0;
};

#endif
