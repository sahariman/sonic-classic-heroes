#ifndef PLAYERS_H
#define PLAYERS_H

#include "Player.h"

class Sonic : public Player {

	Texture idleTexture;
	Texture movingRight;
	Texture movingLeft;
	Texture jumpingTexture;
	Texture flyingTexture;
	string lastState;
	Music jumpMusic;

public:

	Sonic(float x, float y) :Player(x, y, idleTexture, "Sonic") {
		idleTexture.loadFromFile("../Data/0right_still.png");
		movingRight.loadFromFile("../Data/0right_run.png");
		movingLeft.loadFromFile("../Data/0left_run.png");
		jumpingTexture.loadFromFile("../Data/0upR.png");
		flyingTexture.loadFromFile("../Data/flyingSonic.png");
		lastState = "";
	}

	void update(RenderWindow& window, float deltaTime, char** lvl, int height, int width) override {
		handleInput();
		move(deltaTime);

		currentSpeed = abs(movement.getVelocityX());
		speedRatio = movement.getMaxVelocityX() > 0 ? currentSpeed / movement.getMaxVelocityX() : 0;

		applyGravity(deltaTime, lvl, height, width);

		if (!isFlying && getDirection() == 0 && getOnGround()) {
			currentState = "Idle";
		}

		if (currentState != lastState) {
			if (currentState == "Idle") {
				animation.setTexture(&idleTexture);
				animation.setFrameCount(1);
				animation.setSwitchTime(0.0f);
			}
			else if (currentState == "Moving Right") {
				animation.setTexture(&movingRight);
				animation.setFrameCount(8);
				animation.setSwitchTime(0.15f * (1.0f - speedRatio) + 0.05f);
			}
			else if (currentState == "Moving Left") {
				animation.setTexture(&movingLeft);
				animation.setFrameCount(8);
				animation.setSwitchTime(0.15f * (1.0f - speedRatio) + 0.05f);
			}
			else if (currentState == "Jumping") {
				animation.setTexture(&jumpingTexture);
				animation.setFrameCount(8);
				animation.setSwitchTime(0.1f);
			}
			else if (currentState == "Flying") {
				animation.setTexture(&flyingTexture);
				animation.setFrameCount(2);
				animation.setSwitchTime(0.15f);
			}
			else {
				animation.setTexture(&idleTexture);
				animation.setFrameCount(1);
				animation.setSwitchTime(0.0f);
				currentState = "Idle";
			}
			lastState = currentState;
		}

		animation.update(deltaTime);
		if (animation.getTexture()) {
			sprite.setTexture(*animation.getTexture());
			sprite.setTextureRect(animation.getRect());
		}

		if (isInvincible) {
			invincibilityTimer -= deltaTime;
			if (invincibilityTimer <= 0) {
				isInvincible = false;
				invincibilityTimer = 1.0f;
			}
		}

		if (damageCooldown > 0) {
			damageCooldown -= deltaTime;
		}

		if (!isInvincible)window.draw(sprite);
	}

};

class Tails :public Player {

	Texture idleTexture;
	Texture movingRight;
	Texture movingLeft;
	Texture jumpingTexture;
	Texture flyingTexture;
	string lastState;

public:

	Tails(float x, float y) :Player(x, y, idleTexture, "Tails") {
		idleTexture.loadFromFile("../Data/idleTails.png");
		movingRight.loadFromFile("../Data/joggingTails.png");
		movingLeft.loadFromFile("../Data/joggingTails2.png");
		jumpingTexture.loadFromFile("../Data/jumpingTails.png");
		flyingTexture.loadFromFile("../Data/flyingTails.png");
		lastState = "";
	};

	void update(RenderWindow& window, float deltaTime, char** lvl, int height, int width) override {
		handleInput();
		move(deltaTime);

		currentSpeed = abs(movement.getVelocityX());
		speedRatio = movement.getMaxVelocityX() > 0 ? currentSpeed / movement.getMaxVelocityX() : 0;

		applyGravity(deltaTime, lvl, height, width);

		if (!isFlying && getDirection() == 0 && getOnGround()) {
			currentState = "Idle";
		}

		if (currentState != lastState) {
			if (currentState == "Idle") {
				animation.setTexture(&idleTexture);
				animation.setFrameCount(1);
				animation.setSwitchTime(0.0f);
			}
			else if (currentState == "Moving Right") {
				animation.setTexture(&movingRight);
				animation.setFrameCount(10);
				animation.setSwitchTime(0.15f * (1.0f - speedRatio) + 0.05f);
			}
			else if (currentState == "Moving Left") {
				animation.setTexture(&movingLeft);
				animation.setFrameCount(10);
				animation.setSwitchTime(0.15f * (1.0f - speedRatio) + 0.05f);
			}
			else if (currentState == "Jumping") {
				animation.setTexture(&jumpingTexture);
				animation.setFrameCount(6);
				animation.setSwitchTime(0.1f);
			}
			else if (currentState == "Flying") {
				animation.setTexture(&flyingTexture);
				animation.setFrameCount(4);
				animation.setSwitchTime(0.15f);
			}
			else {
				animation.setTexture(&idleTexture);
				animation.setFrameCount(1);
				animation.setSwitchTime(0.0f);
				currentState = "Idle";
			}
			lastState = currentState;
		}

		animation.update(deltaTime);
		if (animation.getTexture()) {
			sprite.setTexture(*animation.getTexture());
			sprite.setTextureRect(animation.getRect());
		}

		if (isInvincible) {
			invincibilityTimer -= deltaTime;
			if (invincibilityTimer <= 0) {
				isInvincible = false;
				invincibilityTimer = 1.0f;
			}
		}
		if (damageCooldown > 0) {
			damageCooldown -= deltaTime;
		}
		if (!isInvincible)window.draw(sprite);
	}

};

class Knuckles : public Player {

	Texture idleTexture;
	Texture movingRight;
	Texture movingLeft;
	Texture jumpingTexture;
	Texture flyingTexture;
	Texture punchingTexture;
	string lastState;

public:

	Knuckles(float x, float y) :Player(x, y, idleTexture, "Knuckles") {
		idleTexture.loadFromFile("../Data/standingKnuckles.png");
		movingRight.loadFromFile("../Data/joggingKnuckles.png");
		movingLeft.loadFromFile("../Data/joggingKnuckles2.png");
		jumpingTexture.loadFromFile("../Data/jumpingKnuckles.png");
		flyingTexture.loadFromFile("../Data/flyingKnuckles.png");
		punchingTexture.loadFromFile("../Data/punchingKnucklesFrames.png");
		lastState = "";
	};

	void update(RenderWindow& window, float deltaTime, char** lvl, int height, int width) override {
		handleInput();
		move(deltaTime);

		currentSpeed = abs(movement.getVelocityX());
		speedRatio = currentSpeed / movement.getMaxVelocityX();

		applyGravity(deltaTime, lvl, height, width);

		if (!isFlying && getDirection() == 0 && getOnGround()) {
			currentState = "Idle";
		}

		if (currentState == "Idle") {
			animation.setTexture(&idleTexture);
			animation.setFrameCount(1);
			animation.setSwitchTime(0.0f);
		}
		else if (currentState == "Moving Right") {
			animation.setTexture(&movingRight);
			animation.setFrameCount(10);
			animation.setSwitchTime(0.15f * (1.0f - speedRatio) + 0.05f);
		}
		else if (currentState == "Moving Left") {
			animation.setTexture(&movingLeft);
			animation.setFrameCount(10);
			animation.setSwitchTime(0.15f * (1.0f - speedRatio) + 0.05f);
		}
		else if (currentState == "Jumping") {
			animation.setTexture(&jumpingTexture);
			animation.setFrameCount(16);
			animation.setSwitchTime(0.1f);
		}
		else if (currentState == "Flying") {
			animation.setTexture(&flyingTexture);
			animation.setFrameCount(1);
			animation.setSwitchTime(0.0f);
		}
		else if (currentState == "Punching") {
			animation.setTexture(&punchingTexture);
			animation.setFrameCount(5);
			animation.setSwitchTime(0.1f);
		}
		else {
			animation.setTexture(&idleTexture);
			animation.setFrameCount(1); 
			animation.setSwitchTime(0.0f);  
			currentState = "Idle";
		}

		animation.update(deltaTime);
		if (animation.getTexture()) {
			sprite.setTexture(*animation.getTexture());
			sprite.setTextureRect(animation.getRect());
		}

		// Handle invincibility timer
		if (isInvincible) {
			invincibilityTimer -= deltaTime;
			if (invincibilityTimer <= 0) {
				isInvincible = false;
				invincibilityTimer = 1.0f;
			}
		}
		if (damageCooldown > 0) {
			damageCooldown -= deltaTime;
		}
		if (!isInvincible)window.draw(sprite);
	}

};

#endif