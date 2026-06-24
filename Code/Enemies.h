#ifndef ENEMIES_H
#define ENEMIES_H

#include "Enemy.h"
#include "Player.h"

class CrabMeat : public Enemy {

	float maxX, minX;
	int horizontalDirection;
	sf::Clock shootClock;
	sf::Sprite shootSprite;
	sf::Texture shootTexture;
	Texture idleTexture;

public:

	CrabMeat(float x, float y, float s, bool on_ground, float maxX = 500, float minX = 0, int direction = 1, string name = "Crab Meat",
		int hPoints = 4, float time = 0.0f, bool alive = false)
		: Enemy(x, y, idleTexture, s, on_ground, direction, name, hPoints, time, alive), shootTexture(shootTexture), shootSprite(shootTexture){
		horizontalDirection = 1;
		this->maxX = maxX;
		this->minX = minX;
		idleTexture.loadFromFile("../Data/CrabMeat.png");
		shootTexture.loadFromFile("../Data/Projectile.png");
	}

	void move(float deltaTime) {
		float dx = speed * deltaTime * horizontalDirection;
		setPositionX(getPositionX() + dx);
		if (getPositionX() <= minX || getPositionX() >= maxX) {
			horizontalDirection *= -1;
		}

	}

	void update(RenderWindow& window, float deltaTime, char** lvl, int height, int width, float playerX=0, float playerY=0) {
		move(deltaTime);
		if (shootClock.getElapsedTime().asSeconds() >= 5.0f) {
			for (int i = 0;i < 100;i++) {
				if (projectiles[i] == nullptr) {
					projectiles[i] = new Projectiles(shootTexture, 2.0f, getPositionX(), getPositionY(), true, 20, 20, 1);
					break;
				}
			}
			shootClock.restart();
		}
		for (int i = 0;i < 100;i++) {
			if (projectiles[i] != nullptr) {
				projectiles[i]->moveProjectile(3.0f);
				projectiles[i]->draw(window);
			}
		}
		animation.setTexture(&idleTexture);
		animation.setFrameCount(2);
		animation.setSwitchTime(0.06f);
		animation.update(deltaTime);
		if (animation.getTexture()) {
			sprite.setTexture(*animation.getTexture());
			sprite.setTextureRect(animation.getRect());
		}
		window.draw(sprite);
	}

	void drawProjectile(sf::RenderWindow& window) {
		for (int i = 0;i < 100;i++) {
			if (projectiles[i] != nullptr) {
				projectiles[i]->draw(window);
			}
		}
	}
};

class BatBrain : public Enemy {

	Texture idleTexture;
	float followSpeed;
	float followDistance;
	float attackDistance;

public:

	BatBrain(float x, float y, bool on_ground = false, int direction = 1,
		string name = "BatBrain", float speed = 1500.0f, int hPoints = 3)
		: Enemy(x, y, idleTexture, speed, on_ground, direction, name, hPoints) {
		idleTexture.loadFromFile("../Data/BatBrain.png");
		followSpeed = 300.0f;
		followDistance = 500.0f;
		attackDistance = 100.0f;
	}

	void moveTowardsPlayer(float playerX, float playerY, float deltaTime) {
		float dx = playerX - getPositionX();
		float dy = playerY - getPositionY();
		float distance = sqrt(dx * dx + dy * dy);

		// Always follow regardless of distance
		if (distance > 0) {
			dx /= distance;
			dy /= distance;
		}

		// Move towards player
		float newX = getPositionX() + dx * followSpeed * deltaTime;
		float newY = getPositionY() + dy * followSpeed * deltaTime;

		setPositionX(newX);
		setPositionY(newY);

		// Update direction based on movement
		if (dx > 0) {
			setDirection(1);
		}
		else if (dx < 0) {
			setDirection(-1);
		}
	}

	void update(RenderWindow& window, float deltaTime, char** lvl, int height, int width, float playerX = 0, float playerY = 0) override {
		moveTowardsPlayer(playerX, playerY, deltaTime);

		animation.setTexture(&idleTexture);
		animation.setFrameCount(9);
		animation.setSwitchTime(0.06);
		animation.update(deltaTime);

		if (animation.getTexture()) {
			sprite.setTexture(*animation.getTexture());
			sprite.setTextureRect(animation.getRect());
		}
		window.draw(sprite);
	}
};

class BeeBot :public Enemy {
	int verticalDirection;
	float maxY, minY;
	sf::Clock shootClock;
	Projectiles* projectile[100];
	Texture shootTexture;
	Texture idleTexture;

public:

	BeeBot(float x, float y, float s, bool on_ground, int direction = 1,
		string name = "Bee Bot", int hPoints = 5, float time = 0.0f, bool alive = false, int maxY = 200, int minY = 100)
		:Enemy(x, y, idleTexture, s, on_ground, direction, name, hPoints, time, alive), shootTexture(shootTexture) {
		this->maxY = maxY;
		this->minY = minY;
		verticalDirection = 1;
		for (int i = 0;i < 100;i++) {
			projectile[i] = nullptr;
		}
		idleTexture.loadFromFile("../Data/BeeBot.png");
		shootTexture.loadFromFile("../Data/Projectile.png");
	}

	void move(float deltaTime) {
		float dx = speed * deltaTime * direction;
		setPositionX(getPositionX() + dx);

		float dy = speed * deltaTime * verticalDirection;
		setPositionY(getPositionY() + dy);

		if (getPositionY() >= maxY || getPositionY() <= minY) {
			verticalDirection *= -1;
		}
	}

	void update(RenderWindow& window, float deltaTime, char** lvl, int height, int width, float playerX=0, float playerY=0) {
		move(deltaTime);
		if (shootClock.getElapsedTime().asSeconds() >= 5.0f) {
			for (int i = 0;i < 100;i++) {
				if (projectile[i] == nullptr) {
					projectile[i] = new Projectiles(shootTexture, 2.0f, getPositionX(), getPositionY(), true, 20, 20, 1);

					cout << "h" << endl;
					break;
				}
			}
			shootClock.restart();
		}
		for (int i = 0;i < 100;i++) {
			if (projectile[i] != nullptr) {
				projectile[i]->moveProjectile(3.0f);
				projectile[i]->draw(window);
			}
		}
		animation.setTexture(&idleTexture);
		animation.setFrameCount(2);
		animation.setSwitchTime(0.06);
		animation.update(deltaTime);
		if (animation.getTexture()) {
			sprite.setTexture(*animation.getTexture());
			sprite.setTextureRect(animation.getRect());
		}
		window.draw(sprite);
	}

	void drawProjectile(sf::RenderWindow& window) {
		for (int i = 0;i < 100;i++) {
			if (projectile[i] != nullptr) {
				projectile[i]->draw(window);
			}
		}
	}

	~BeeBot() {
		for (int i = 0;i < 100;i++) {
			delete[] projectile[i];
		}
	}
};


class MotoBug : public Enemy {

	Texture idleTexture;
	float followSpeed;
	float followDistance;
	float attackDistance;

public:

	MotoBug(float x, float y, float s, bool on_ground,
		int direction = 1, string name = "Moto Bug", int hPoints = 2, float time = 0.0f, bool alive = false)
		: Enemy(x, y, idleTexture, s, on_ground, direction, name, hPoints, time, alive) {
		idleTexture.loadFromFile("../Data/MotoBug.png");
		followSpeed = 200.0f;  // Slightly slower than BatBrain since it's on ground
		followDistance = 400.0f;
		attackDistance = 80.0f;
	}

	void moveTowardsPlayer(float playerX, float playerY, float deltaTime) {
		float dx = playerX - getPositionX();
		float distance = abs(dx);

		// Only follow if player is within follow distance
		if (distance <= followDistance) {
			// Normalize direction if not zero
			if (distance > 0) {
				dx /= distance;
			}

			// Move towards player horizontally
			float newX = getPositionX() + dx * followSpeed * deltaTime;
			setPositionX(newX);

			// Update direction based on movement
			if (dx > 0) {
				setDirection(1);
			}
			else if (dx < 0) {
				setDirection(-1);
			}
		}
	}

	void update(RenderWindow& window, float deltaTime, char** lvl, int height, int width, float playerX = 0, float playerY = 0) override {
		if (playerX != 0 && playerY != 0) {  // Only follow if player position is provided
			moveTowardsPlayer(playerX, playerY, deltaTime);
		}
		else {
			// Default movement if no player position
			float dx = speed * deltaTime * getDirection();
			setPositionX(getPositionX() + dx);
		}

		animation.setTexture(&idleTexture);
		animation.setFrameCount(6);
		animation.setSwitchTime(0.06);
		animation.update(deltaTime);
		if (animation.getTexture()) {
			sprite.setTexture(*animation.getTexture());
			sprite.setTextureRect(animation.getRect());
		}
		window.draw(sprite);
	}
};

class EggStinger :public Enemy {

	float maxX, minX;
	int horizontalDirection;
	float dropTimer;
	bool dropping;
	bool rising;
	float startY;
	float startX;
	char** levelGrid;
	int floor;
	Texture idleTexture;

public:

	EggStinger(float x, float y, float speed,
		bool on_ground, float maxX = 500, float minX = 0, int direction = 1, string name = "Egg Stinger",
		int hPoints = 4, float time = 0.0f, bool alive = false)
		: Enemy(x, y, idleTexture, speed, on_ground, direction, name, hPoints, time, alive) {
		idleTexture.loadFromFile("../Data/EggStinger (1).png");
		this->maxX = maxX;
		this->minX = minX;
		horizontalDirection = 1;
		dropTimer = 0;
		dropping = false;
		rising = false;
		startY = y;
		startX = x;

		floor = 64*11;
	}

	void move(float deltaTime, RenderWindow& window, char** lvl) {
		dropTimer += deltaTime;

		if (dropTimer >= 10.0f && !dropping) {
			dropping = true;
			dropTimer = 0;
		}
		if (dropping) {
			setPositionY(getPositionY() + speed * deltaTime);

			if (getPositionY() <= floor) {
				setPositionY(floor);
				dropping = false;
				rising = true;
				int x = static_cast<int>(getPositionX() / 64);
				int y = static_cast<int>(getPositionY() / 64);
				lvl[y][x] = ' ';

			}
		}
		else if (rising) {
			setPositionY(getPositionY() - speed * deltaTime);
			if (getPositionY() <= startY) {
				setPositionY(startY);
				rising = false;
			}
		}
		else {
			float dx = speed * deltaTime * horizontalDirection;
			setPositionX(getPositionX() + dx);
			if (getPositionX() <= minX || getPositionX() >= maxX) {
				horizontalDirection *= -1;
			}
		}

	}

	void update(RenderWindow& window, float deltaTime, char** lvl, int height, int width, float playerX=0, float playerY=0) {
		move(deltaTime, window, lvl);
		animation.setTexture(&idleTexture);
		animation.setFrameCount(5);
		animation.setSwitchTime(0.06);
		animation.update(deltaTime);
		if (animation.getTexture()) {
			sprite.setTexture(*animation.getTexture());
			sprite.setTextureRect(animation.getRect());
		}
		window.draw(sprite);
	}
};

#endif
