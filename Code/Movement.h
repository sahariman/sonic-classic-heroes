#ifndef MOVEMENT_H
#define MOVEMENT_H

class Movement {

	float acceleration;
	float deceleration;
	float terminalVelocity;
	float gravity;
	float velocityX;
	float velocityY;
	float maxVelocityX;

public:

	Movement() {
		acceleration = 2000;       
		deceleration = 1500;     
		terminalVelocity = 1200;   
		gravity = 1500;           
		velocityX = 0;            
		velocityY = 0;            
		maxVelocityX = 0;          

	}

	void setAcceleration(float acceleration) {
		this->acceleration = acceleration;
	}
	float getAcceleration()const {
		return acceleration;
	}

	void setDeceleration(float deceleration) {
		this->deceleration = deceleration;
	}
	float getDeceleration()const {
		return deceleration;
	}

	void setTerminalVelocity(float terminalVelocity) {
		this->terminalVelocity = terminalVelocity;
	}
	float getTerminalVelocity()const {
		return terminalVelocity;
	}

	void setVelocityX(float velocityX) {
		this->velocityX = velocityX;
	}
	float getVelocityX()const {
		return velocityX;
	}

	void setVelocityY(float velocityY) {
		this->velocityY = velocityY;
	}
	float getVelocityY()const {
		return velocityY;
	}

	void setMaxVelocityX(float maxVelocityX) {
		this->maxVelocityX = maxVelocityX;
	}
	float getMaxVelocityX()const {
		return maxVelocityX;
	}

	void setGravity(float gravity) {
		this->gravity = gravity;
	}
	float getGravity()const {
		return gravity;
	}

};

#endif

