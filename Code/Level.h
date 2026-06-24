#ifndef LEVEL_H
#define LEVEL_H

#include "Players.h"
#include "Enemies.h"
#include "Obstacles.h"
#include "Collectibles.h"
#include <fstream>
#include <string>

using namespace std;
using namespace sf;

class Level {

    int levelNo;
    int healthPoints;
    int height;
    int width;
    int activePlayer;
    int currentEnemyIndex;

    int activePositionX;
    int secondPositionX;
    int thirdPositionX;
    int positionY;

    float spawnInterval;

    Clock timer;

    const Texture& backgroundTexture;
    const Texture& wallTex1;
    const Texture& wallTex2;
    const Texture& wallTex3;

    Sprite backgroundSprite;
    Sprite wallTex1Sprite;
    Sprite wallTex2Sprite;
    Sprite wallTex3Sprite;

    char** lvl;
    string filePath;

    //Section section;
    Player* player[3];
    Enemy* enemy[4];
    Collectible* collectible[10];
    Spikes* spikes[5];
    View camera;

    bool levelActive;
    bool gameOver = false;
    bool wasZPressed = false;

    Font levelFont;
    /*Text LevelText;*/
    Text healthPointText;

public:

    Level(int levelNo, const Texture& texture, int healthPoints, const Texture& wallTex1, const Texture& wallTex2, const Texture& wallTex3, const Font& levelFont)
        : levelNo(levelNo), backgroundTexture(texture), backgroundSprite(backgroundTexture), healthPoints(healthPoints),
        wallTex1(wallTex1), wallTex2(wallTex2), wallTex3(wallTex3),
        wallTex1Sprite(wallTex1), wallTex2Sprite(wallTex2), wallTex3Sprite(wallTex3),
        healthPointText(levelFont), camera(FloatRect({ 0, 0 }, { 1200, 900 }))
    {
        healthPointText.setCharacterSize(20);
        healthPointText.setFillColor(Color::White);
        float scaleX = 1200.f / backgroundTexture.getSize().x;
        float scaleY = 900.f / backgroundTexture.getSize().y;
        backgroundSprite.setScale({ scaleX, scaleY });

        activePositionX = 250;
        secondPositionX = 150;
        thirdPositionX = 50;
        positionY = 100;

        player[0] = new Sonic(activePositionX, positionY);
        player[2] = new Tails(secondPositionX, positionY);
        player[1] = new Knuckles(thirdPositionX, positionY);

        levelActive = false;
        gameOver = false;
        activePlayer = 0;
        currentEnemyIndex = 0;

        spawnInterval = 5.0f;

        if (levelNo == 1) {
            height = 14;
            width = 200;
            enemy[0] = new CrabMeat(500, 64 * 10, 500.0f, true, 1000, 500);
            enemy[1] = new BatBrain(2100, 200); 
            enemy[2] = new BeeBot(300, 300, 1500.0f, true);
            enemy[3] = new MotoBug(64 * 100, 64 * 10, 1500.0f, true);
            for (int i = 0; i < 4; ++i) {
                enemy[i]->setActive(true);
            }
            collectible[0] = new Rings("Rings", 1000, 64 * 10, false);
            collectible[1] = new Rings("Rings", 1500, 64 * 10, false);
            collectible[2] = new ExtraLives("ExtraLives", 2400, 64 * 10 - 50, false);
            collectible[3] = new ExtraLives("ExtraLives", 3000, 64 * 10, false);
            collectible[4] = new SpecialBoost("SpecialBoost", 4700, 64 * 10, false);
            collectible[5] = new SpecialBoost("SpecialBoost", 6000, 64 * 10, false);
            collectible[6] = new Rings("Rings", 7000, 64 * 10, false);
            collectible[7] = new Rings("Rings", 7700, 64 * 10, false);
            collectible[8] = new ExtraLives("ExtraLives", 9000, 64 * 10, false);
            collectible[9] = new SpecialBoost("SpecialBoost", 12000, 64 * 10,false);

            spikes[0] = new Spikes("Spikes", false, 2000, 64 * 10);
            spikes[1] = new Spikes("Spikes", false, 3500, 64 * 10);
            spikes[2] = new Spikes("Spikes", false, 6500, 64 * 10);
            spikes[3] = new Spikes("Spikes", false, 8500, 64 * 10);
            spikes[4] = new Spikes("Spikes", false, 10000, 64 * 10);
        }
        else if (levelNo == 2) {
            height = 14;
            width = 250;
            enemy[0] = new CrabMeat(500, 64 * 10, 750.0f, true);
            enemy[1] = new BatBrain(2100, 200);  
            enemy[2] = new BeeBot(300, 300, 750.0f, true);
            enemy[3] = new MotoBug(64 * 100, 64 * 10, 750.0f, true);
            for (int i = 0; i < 4; ++i) {
                enemy[i]->setActive(true);  
            }
            collectible[0] = new Rings("Rings", 1000, 64 * 10, false);
            collectible[1] = new Rings("Rings", 1500, 64 * 10, false);
            collectible[2] = new ExtraLives("ExtraLives", 2400, 64 * 10 - 50, false);
            collectible[3] = new ExtraLives("ExtraLives", 3500, 64 * 10, false);
            collectible[4] = new SpecialBoost("SpecialBoost", 5000, 64 * 10, false);
            collectible[5] = new SpecialBoost("SpecialBoost", 6500, 64 * 10, false);
            collectible[6] = new Rings("Rings", 7000, 64 * 10, false);
            collectible[7] = new Rings("Rings", 7700, 64 * 10, false);
            collectible[8] = new ExtraLives("ExtraLives", 9000, 64 * 10, false);
            collectible[9] = new SpecialBoost("SpecialBoost", 12000, 64 * 10, false);

            spikes[0] = new Spikes("Spikes", false, 3000, 64 * 10);
            spikes[1] = new Spikes("Spikes", false, 4500, 64 * 10);
            spikes[2] = new Spikes("Spikes", false, 6000, 64 * 10);
            spikes[3] = new Spikes("Spikes", false, 8500, 64 * 10);
            spikes[4] = new Spikes("Spikes", false, 11000, 64 * 10);
        }
        else if (levelNo == 3) {
            height = 14;
            width = 300;
            enemy[0] = new CrabMeat(500, 64 * 10, 750.0f, true);
            enemy[1] = new BatBrain(3100, 200);  
            enemy[2] = new BeeBot(2100, 300, 750.0f, true);
            enemy[3] = new MotoBug(64 * 100, 64 * 10, 750.0f, true);
            for (int i = 0; i < 4; ++i) {
                enemy[i]->setActive(true);  
            }
            collectible[0] = new Rings("Rings", 2000, 64 * 10, false);
            collectible[1] = new Rings("Rings", 3500, 64 * 10, false);
            collectible[2] = new ExtraLives("ExtraLives", 4400, 64 * 10 - 50, false);
            collectible[3] = new ExtraLives("ExtraLives", 6000, 64 * 10, false);
            collectible[4] = new SpecialBoost("SpecialBoost", 7700, 64 * 10, false);
            collectible[5] = new SpecialBoost("SpecialBoost", 9000, 64 * 10, false);
            collectible[6] = new Rings("Rings", 10000, 64 * 10, false);
            collectible[7] = new Rings("Rings", 1200, 64 * 10, false);
            collectible[8] = new ExtraLives("ExtraLives", 14000, 64 * 10, false);
            collectible[9] = new SpecialBoost("SpecialBoost", 16000, 64 * 10, false);

            spikes[0] = new Spikes("Spikes", false, 3000, 64 * 10);
            spikes[1] = new Spikes("Spikes", false, 5500, 64 * 10);
            spikes[2] = new Spikes("Spikes", false, 7500, 64 * 10);
            spikes[3] = new Spikes("Spikes", false, 9500, 64 * 10);
            spikes[4] = new Spikes("Spikes", false, 15000, 64 * 10);
        }
        else if (levelNo == 4) {
            height = 14;
            width = 19;
            enemy[0] = new EggStinger(100, 100, 750.0f, false, 19 * 64, 0);
            enemy[0]->setActive(true);
            for (int i = 1; i < 4;i++) {
                enemy[i] = nullptr;
            }
            collectible[0] = new Rings("Rings", 500, 64 * 10, false);
            collectible[1] = new Rings("Rings", 1500, 64 * 10, false);
            collectible[2] = new ExtraLives("ExtraLives", 2400, 64 * 10 - 50, false);
            collectible[3] = new ExtraLives("ExtraLives", 3000, 64 * 10, false);
            collectible[4] = new SpecialBoost("SpecialBoost", 4700, 64 * 10, false);
            collectible[5] = new SpecialBoost("SpecialBoost", 6000, 64 * 10, false);
            collectible[6] = new Rings("Rings", 7000, 64 * 10, false);
            collectible[7] = new Rings("Rings", 7700, 64 * 10, false);
            collectible[8] = new ExtraLives("ExtraLives", 9000, 64 * 10, false);
            collectible[9] = new SpecialBoost("SpecialBoost", 12000, 64 * 10, false);

            spikes[0] = new Spikes("Spikes", false, 2000, 64 * 10);
            spikes[1] = new Spikes("Spikes", false, 3500, 64 * 10);
            spikes[2] = new Spikes("Spikes", false, 6500, 64 * 10);
            spikes[3] = new Spikes("Spikes", false, 8500, 64 * 10);
            spikes[4] = new Spikes("Spikes", false, 10000, 64 * 10);

            
        }

        if (levelNo == 1)filePath = "../Data/level1_layout.txt";
        else if (levelNo == 2)filePath = "../Data/level2_layout.txt";
        else if (levelNo == 3)filePath = "../Data/level3_layout.txt";
        else if (levelNo == 4)filePath = "../Data/level4_layout.txt";

        ifstream inputFile(filePath);

        lvl = new char* [height];
        for (int i = 0; i < height; i++) {
            lvl[i] = new char[width];
        }

        string line;
        for (int row = 0; row < height; row++) {
            getline(inputFile, line);  
            for (int col = 0; col < width; col++) {
                lvl[row][col] = line[col]; 
            }
        }

        inputFile.close();
    }

    void displayLevel(RenderWindow& window) {
        window.setView(camera);

        sf::Vector2u textureSize = backgroundSprite.getTexture().getSize();

        float spriteWidth = textureSize.x * backgroundSprite.getScale().x;
        float spriteHeight = textureSize.y * backgroundSprite.getScale().y;

        for (int i = 0; i < height; i++) {
            for (int j = 0; j < width; j++) {
                backgroundSprite.setPosition({ j * spriteWidth, i * spriteHeight });
                window.draw(backgroundSprite);
            }
        }

        for (int i = 0; i < height; i++) {
            for (int j = 0; j < width; j++) {
                if (lvl[i][j] == 'w') {
                    wallTex2Sprite.setPosition(sf::Vector2f(j * 64, i * 64));
                    window.draw(wallTex2Sprite);
                }
                else if (lvl[i][j] == 'q') {
                    wallTex1Sprite.setPosition(sf::Vector2f(j * 64, i * 64));
                    window.draw(wallTex1Sprite);
                }
                else if (lvl[i][j] == 'e') {
                    wallTex3Sprite.setPosition(sf::Vector2f(j * 64, i * 64));
                    window.draw(wallTex3Sprite);
                }
            }
        }
        for (int i = 0;i < 10;i++) {
            collectible[i]->setPositionX(collectible[i]->getPositionX());
            collectible[i]->setPositionY(collectible[i]->getPositionY());
            window.draw(collectible[i]->getSprite());
        }
        for (int i = 0;i < 5;i++) {
            spikes[i]->setPositionX(spikes[i]->getPositionX());
            spikes[i]->setPositionY(spikes[i]->getPositionY());
            window.draw(spikes[i]->getSprite());
        }
        if (player[2]->getPositionX() > width * 64)levelActive = false;

    }

    void updateCamera() {

        float playerX = player[activePlayer]->getPositionX();
        float playerY = player[activePlayer]->getPositionY();

        float maxViewX = std::max(0.f, (float)(width * 64) - 600.f);
        float maxViewY = std::max(0.f, (float)(height * 64) - 450.f);

        float minViewX = std::min(600.f, maxViewX);
        float minViewY = std::min(450.f, maxViewY);

        float viewX = std::clamp(playerX, minViewX, maxViewX);
        float viewY = std::clamp(playerY, minViewY, maxViewY);

        camera.setCenter({ viewX, viewY });
    }

    void handleInput() {
        // Edge-detect the Z key so switching happens once per press,
        // not once per frame while the key is held down.
        bool zPressedNow = Keyboard::isKeyPressed(Keyboard::Key::Z);
        if (zPressedNow && !wasZPressed) {
            switchCharacter();
        }
        wasZPressed = zPressedNow;
    }

    void switchCharacter() {

        int lastActivePlayer = activePlayer;
        activePlayer = (activePlayer + 1) % 3;

        for (int i = 0;i < 3;i++) {
            player[i]->switchCharacter();
        }

        float lastX = player[lastActivePlayer]->getPositionX();
        float lastY = player[lastActivePlayer]->getPositionY();

        int thirdPlayer = 3 - (lastActivePlayer + activePlayer);

        player[activePlayer]->setPositionX(lastX);
        player[activePlayer]->setPositionY(lastY);

        float distance = 75.0f; 

        if (activePlayer == 0) { 
            player[1]->setPositionX(lastX + distance);   
            player[2]->setPositionX(lastX - distance);   
        }
        else if (activePlayer == 1) { 
            player[0]->setPositionX(lastX - distance);   
            player[2]->setPositionX(lastX + distance);  
        }
        else if (activePlayer == 2) { 
            player[0]->setPositionX(lastX + distance);  
            player[1]->setPositionX(lastX - distance);  
        }
    }

    void update(RenderWindow& window, float deltaTime) {
        levelActive = true;
        displayLevel(window);
        updateCamera();
        playerUpdate(window, deltaTime);
        enemyUpdate(window, deltaTime);
        handleInput();
        updateHealthPointText(window);
        updateCollectibles(window, deltaTime);
        updateObstacles(window, deltaTime);
    }

    void updateHealthPointText(RenderWindow& window) {
        healthPointText.setString("HEALTH POINTS: " + std::to_string(healthPoints));
        sf::Vector2f cameraPos = camera.getCenter();
        healthPointText.setPosition({ cameraPos.x + 300, cameraPos.y - 400 });

        window.draw(healthPointText);
    }

    void updateCollectibles(RenderWindow& window, float deltaTime) {
        for (int i = 0;i < 10;i++) {
            collectible[i]->update(window, deltaTime);
        }
    }

    void updateObstacles(RenderWindow& window, float deltaTime) {
        for (int i = 0;i < 5;i++) {
            spikes[i]->update(window, deltaTime);
        }
    }

    void playerUpdate(RenderWindow& window, float deltaTime) {
        static sf::Clock damageCooldown;
        static sf::Clock spikeCooldown;

        for (int i = 0; i < 3; i++) {
            player[i]->update(window, deltaTime, lvl, height, width);
        }

        if (player[activePlayer]->getPositionY() > 1000) {
            gameOver=true;
        }

        for (int i = 0; i < 10; i++) {
            if (!collectible[i]->getIsCollected()) {
                if (collectible[i]->collect(*player[activePlayer])) {
                    if (collectible[i]->getType() == "ExtraLives") {
                        healthPoints++;
                    }
                    collectible[i]->setPositionX(-1000);
                    collectible[i]->setPositionY(-1000);
                }
            }
        }

        if (spikeCooldown.getElapsedTime().asSeconds() > 1.0f) {
            for (int i = 0; i < 5; i++) {
                if (spikes[i]->collide(*player[activePlayer])) {
                    if (player[activePlayer]->getBottom() > spikes[i]->getPositionY() &&
                        player[activePlayer]->getTop() < spikes[i]->getPositionY() + 10 &&
                        player[activePlayer]->getMovement().getVelocityY() > 0) {

                        healthPoints--;
                        player[activePlayer]->getMovement().setVelocityY(-15.0f); 
                        spikeCooldown.restart();
                        player[activePlayer]->setIsInvincible(true);
                        damageCooldown.restart();
                    }
                }
            }
        }

        if (player[activePlayer]->getIsInvincible() &&
            damageCooldown.getElapsedTime().asSeconds() > 1.0f) {
            player[activePlayer]->setIsInvincible(false);
        }

        if (levelNo == 4) {
            for (int i = 0;i < 3;i++) {
                if (player[i]->getPositionX() > 15 * 64) {
                    player[i]->setPositionX(15 * 64);
                    player[i]->getMovement().setGravity(100);
                }
            }
        }
        if (levelNo == 1) {
            for (int i = 0;i < 3;i++) {
                player[i]->getMovement().setDeceleration(0);
            }
        }
    }

    void enemyUpdate(RenderWindow& window, float deltaTime) {
        if (levelNo >= 1 && levelNo <= 3) {
            for (int i = 0; i < 4; i++) {
                if (enemy[i] != nullptr) {
                    enemy[i]->update(window, deltaTime, lvl, height, width,
                        player[activePlayer]->getPositionX(),
                        player[activePlayer]->getPositionY());
                    if (enemy[i]->isActive()) {
                        enemy[i]->enemyCollision(*player[activePlayer], healthPoints);
                        enemy[i]->projectileCollision(*player[activePlayer], healthPoints);
                    }
                }
            }
        }
        else if (levelNo == 4) {
            if (enemy[0] && enemy[0]->isActive()) {
                enemy[0]->update(window, deltaTime, lvl, height, width);
            }
        }
    }

    bool getLevelActive() {
        return levelActive;
    }

    ~Level() {
        for (int i = 0;i < 3;i++) {
            delete player[i];
        }
        for (int i = 0;i < height;i++) {
            delete[] lvl[i];
        }
        delete[] lvl;
        for (int i = 0;i < 4;i++) {
            delete enemy[i];
        }
        for (int i = 0;i < 10;i++) {
            delete collectible[i];
        }
        for (int i = 0;i < 5;i++) {
            delete spikes[i];
        }
    }
};
#endif