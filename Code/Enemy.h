#ifndef ENEMY_H
#define ENEMY_H

#include "Character.h"
#include "Projectile.h"

class Enemy : public Character {

protected:

	int healthPoints;
	float shootTimer;
	bool isAlive;
	Projectiles* projectiles[100];
	int count;
	float enemyWidth;
	float enemyHeight;
	float speed;
	bool active;

public:
	Enemy(float x, float y, Texture& texture, float speed, bool on_ground, int direction = 1, string name = "enemy", int hPoints = 0, float time = 0.0f, bool alive = false)
		: Character(x, y, texture, name, on_ground, direction), healthPoints(hPoints), shootTimer(time), isAlive(alive)
		, count(0) {
		enemyWidth = sprite.getGlobalBounds().size.x;
		enemyHeight = sprite.getGlobalBounds().size.y;
		this->speed = speed;
		for (int i = 0;i < 100;i++) {
			projectiles[i] = nullptr;
		}
		active = false;
	}

	void enemyCollision(Player& player, int& healthPoints) {
		float enemyLeft = getPositionX();
		float enemyRight = enemyLeft + sprite.getGlobalBounds().size.x;  
		float enemyTop = getPositionY();
		float enemyBottom = enemyTop + sprite.getGlobalBounds().size.y; 

		float playerLeft = player.getLeft();
		float playerRight = player.getRight();
		float playerTop = player.getTop();
		float playerBottom = player.getBottom();

		if (enemyRight >= playerLeft && enemyLeft <= playerRight &&
			enemyBottom >= playerTop && enemyTop <= playerBottom) {
			if (!player.getIsInvincible()) {
				player.takeDamage();
				healthPoints--;  
			}
		}
	}

	void projectileCollision(Player& player, int& healthPoints) {
		for (int i = 0; i < 100; i++) {
			if (projectiles[i] != nullptr) {
				float projLeft = projectiles[i]->getPositionX();
				float projRight = projLeft + projectiles[i]->getWidth();
				float projTop = projectiles[i]->getPositionY();
				float projBottom = projTop + projectiles[i]->getHeight();

				if (projRight >= player.getLeft() && projLeft <= player.getRight() &&
					projBottom >= player.getTop() && projTop <= player.getBottom()) {
					if (!player.getIsInvincible()) {
						player.takeDamage();
						healthPoints--;
						delete projectiles[i];
						projectiles[i] = nullptr;
					}
				}
			}
		}
	}

	virtual void update(RenderWindow& window, float deltaTime, char** lvl, int height, int width, float playerX=0, float playerY=0) {
		move(deltaTime);
	}

	void setActive(bool isActive) {
		active = isActive;
	}

	bool isActive() const {
		return active;
	}

	virtual void setPlayerX(float x) {};
	virtual void setPlayerY(float y) {};


	~Enemy() {
		for (int i = 0;i < 100;i++) {
			delete[] projectiles[i];
		}
	}
};

#endif
