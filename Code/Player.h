#ifndef PLAYER_H
#define PLAYER_H

#include "Character.h"

class Player : public Character {

protected:

	bool isInvincible;
	bool isFlying;

	float invincibilityTimer;
	float flyTimer;
	float currentSpeed;
	float speedRatio;
	float damageCooldown;

	int activeCharacter;

	string currentState;

public:

	Player(float x, float y, Texture& texture, const string& name, bool onGround = true, int direction = 1, bool abilityApplied = 0) :Character(x, y, texture, name, onGround, direction) {

		isInvincible = false;
		isFlying = false;

		invincibilityTimer = 1;
		flyTimer = 7.0f;
		damageCooldown = 0;

		currentState = "Idle";
		activeCharacter = 1;

		currentSpeed = 0;
		speedRatio = 0;
		movement.setMaxVelocityX(1500.0f);

		sprite.setScale({ 2.5, 2.5 });
	};

	bool checkCollision(float stillObject_x, float stillObject_y) {
		return !(positionX + 32 <= stillObject_x ||
			positionX >= stillObject_x + 32 ||
			positionY + 32 <= stillObject_y ||
			positionY >= stillObject_y + 32);
	}

	void handleInput() { 

		setDirection(0);
		if (Keyboard::isKeyPressed(Keyboard::Key::Left)) {
			setDirection(-1);
			currentState = "Moving Left";
		}
		else if (Keyboard::isKeyPressed(Keyboard::Key::Right)) {
			setDirection(1);
			currentState = "Moving Right";
		}

		if (Keyboard::isKeyPressed(Keyboard::Key::Up) && getOnGround()) {
			movement.setVelocityY(-500);
			setOnGround(false);
			currentState = "Jumping";
		}

		positionX = std::max(positionX, 0.0f);
		positionY = std::max(positionY, 0.0f);
	}

	void move(float deltaTime) override {

		if (getDirection() != 0) {
			float newVelocityX = movement.getVelocityX() + getDirection() * movement.getAcceleration() * deltaTime;
			newVelocityX = std::clamp(newVelocityX, -movement.getMaxVelocityX(), movement.getMaxVelocityX());
			movement.setVelocityX(newVelocityX);
		}
		else {
			float vx = movement.getVelocityX();
			vx = (vx > 0) ? std::max(0.0f, vx - movement.getDeceleration() * deltaTime) : std::min(0.0f, vx + movement.getDeceleration() * deltaTime);
			movement.setVelocityX(vx);
		}

		float vy = movement.getVelocityY() + movement.getGravity() * deltaTime;
		if (vy > movement.getTerminalVelocity())
			vy = movement.getTerminalVelocity();
		movement.setVelocityY(vy);

		float newX = getPositionX() + movement.getVelocityX() * deltaTime;
		float newY = getPositionY() + movement.getVelocityY() * deltaTime;
		setPositionX(newX);
		setPositionY(newY);
	}


	void switchCharacter() {
		if (activeCharacter < 3)activeCharacter++;
		else activeCharacter = 1;
		switch (activeCharacter) {
		case 1: movement.setMaxVelocityX(1500.0f);
			break;
		case 2: movement.setMaxVelocityX(375.0f);
			break;
		case 3: movement.setMaxVelocityX(750.0f);
			break;
		default: movement.setMaxVelocityX(1000.0f);
			break;
		}
	}

	void takeDamage() {
		if (damageCooldown <= 0 && !isInvincible) {
			isInvincible = true;
			invincibilityTimer = 1.0f;
			damageCooldown = 0.5f;  
		}
	}

	void setIsInvincible(bool isInvincible) {
		this->isInvincible = isInvincible;
	}
	bool getIsInvincible() {
		return isInvincible;
	}

	void setInvincibilityTimer(float invicibilityTimer) {
		this->invincibilityTimer = invincibilityTimer;
	}
	float getInvincibilityTimer() {
		return invincibilityTimer;
	}

	void setActiveCharacter(int ac) {
		activeCharacter = ac;
	}
	int getActiveCharacter() {
		return activeCharacter;
	}

	void setIsFlying(bool isFlying) {
		this->isFlying = isFlying;
	}
	bool getIsFlying() {
		return isFlying;
	}

	void applyGravity(float deltaTime, char** lvl, int height, int width) {
		if (isFlying) {
			return;
		}
		if (!lvl || !lvl[0]) return;

		const int tileSize = 64;
		const float scale = 2.5f;

		int hitBoxX = static_cast<int>(8 * scale);
		int hitBoxY = static_cast<int>(5 * scale);
		int Pheight = static_cast<int>(35 * scale);
		int Pwidth = static_cast<int>(24 * scale);

		float x = positionX;
		float y = positionY;

		float offset_y = y + movement.getVelocityY() * deltaTime;

		int checkY = static_cast<int>(offset_y + hitBoxY + Pheight) / tileSize;
		int checkLeftX = static_cast<int>(x + hitBoxX) / tileSize;
		int checkMidX = static_cast<int>(x + hitBoxX + Pwidth / 2) / tileSize;
		int checkRightX = static_cast<int>(x + hitBoxX + Pwidth) / tileSize;

		checkY = std::clamp(checkY, 0, height - 1);
		checkLeftX = std::clamp(checkLeftX, 0, width - 1);
		checkMidX = std::clamp(checkMidX, 0, width - 1);
		checkRightX = std::clamp(checkRightX, 0, width - 1);

		char bottom_left_down = lvl[checkY][checkLeftX];
		char bottom_mid_down = lvl[checkY][checkMidX];
		char bottom_right_down = lvl[checkY][checkRightX];

		bool isTileBelow = (bottom_left_down == 'w' || bottom_mid_down == 'w' || bottom_right_down == 'w' ||
			bottom_left_down == 'q' || bottom_mid_down == 'q' || bottom_right_down == 'q' ||
			bottom_left_down == 'e' || bottom_mid_down == 'e' || bottom_right_down == 'e');

		if (isTileBelow) {
			setOnGround(true);
			movement.setVelocityY(0);

			float tileTopY = (checkY * tileSize) - hitBoxY - Pheight;
			setPositionY(tileTopY);
		}
		else {
			setPositionY(offset_y);
			setOnGround(false);

			movement.setVelocityY(movement.getVelocityY() + movement.getGravity() * deltaTime);

			if (movement.getVelocityY() > movement.getTerminalVelocity()) {
				movement.setVelocityY(movement.getTerminalVelocity());
			}
		}
	}

	void update(RenderWindow& window, float deltaTime, char** lvl, int height, int width) override {
		handleInput();
		move(deltaTime);
		applyGravity(deltaTime, lvl, height, width);

		if (isInvincible) {
			invincibilityTimer -= deltaTime;
			if (invincibilityTimer <= 0) {
				isInvincible = false;
				invincibilityTimer = 1.0f;
			}
		}
	}

	void followLeader(float deltaTime) {
		float leaderX = getPositionX();
		float leaderY = getPositionY();
		float targetX = leaderX + getDirection() * 70.0f; 
		float targetY = leaderY;

		float speed = 5.0f * deltaTime; 
		positionX += (leaderX - positionX) * speed;
		positionY += (leaderY - positionY) * speed;


	}

	void applyPunch() {
		currentState = "Punching";
	}

	void setCurrentState(string currentState) {
		this->currentState = currentState;
	}
	string getCurrentState() {
		return currentState;
	}

	float getFlyTimer() {
		return flyTimer;
	}
	void setFlyTimer(float flyTimer) {
		this->flyTimer = flyTimer;
	}

	float getLeft() const {
		return positionX;
	}

	float getRight() const {
		return positionX + sprite.getGlobalBounds().size.x;
	}

	float getTop() const {
		return positionY;
	}

	float getBottom() const {
		return positionY + sprite.getGlobalBounds().size.y;
	}

};

#endif