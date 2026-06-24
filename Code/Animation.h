#ifndef ANIMATION_H
#define ANIMATION_H

#include <iostream>
#include <fstream>
#include <cmath>
#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>
#include <SFML/System.hpp>
#include <SFML/Audio.hpp>
#include <SFML/Window/Event.hpp>

using namespace std;
using namespace sf;

class Animation {

    Texture* texture;

    int frameCount;
    int currentFrame;
    int row;

    float switchTime;
    float totalTime;

    IntRect uvRect;

public:

    Animation() : texture(nullptr), frameCount(0), currentFrame(0), row(0), switchTime(0.0f), totalTime(0.0f), uvRect({ 0, 0 }, { 0, 0 }) {
    }

    Animation(sf::Texture* tex, int frames, float switchTime, int row = 0) : texture(tex), frameCount(frames), currentFrame(0), row(row), switchTime(switchTime), totalTime(0.0f)
    {
        int frameWidth = tex->getSize().x / frames;
        int frameHeight = tex->getSize().y;
        uvRect = sf::IntRect({ 0, row * frameHeight }, { frameWidth, frameHeight });
    }

    void update(float deltaTime) {
        totalTime += deltaTime;

        if (totalTime >= switchTime) {
            totalTime -= switchTime;
            currentFrame = (currentFrame + 1) % frameCount;

            int frameWidth = texture->getSize().x / frameCount;
            int frameHeight = texture->getSize().y;

            uvRect = sf::IntRect({ currentFrame * frameWidth, row * frameHeight }, { frameWidth, frameHeight });
        }
    }

    const sf::IntRect& getRect() const {
        return uvRect;
    }

    void setTexture(Texture* texture) {
        this->texture = texture;
    }
    Texture* getTexture() {
        return texture;
    }

    void setFrameCount(int frameCount) {
        this->frameCount = frameCount;
    }
    int getFrameCount() {
        return frameCount;
    }

    void setCurrentFrame(int currentFrame) {
        this->currentFrame = currentFrame;
    }
    int getCurrentFrame() {
        return currentFrame;
    }

    void setRow(int row) {
        this->row = row;
    }
    int getRow() {
        return row;
    }

    void setSwitchTime(float switchTime) {
        this->switchTime = switchTime;
    }
    float getSwitchTime() {
        return switchTime;
    }

    void setTotalTime(float totalTime) {
        this->totalTime = totalTime;
    }
    float getTotalTime() {
        return totalTime;
    }
};


#endif // ANIMATION_H

