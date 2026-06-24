#include "Game.h"

int main() {

	Texture backgroundTexture;
	backgroundTexture.loadFromFile("../Data/gameBackground.png");
	Font levelFont;
	levelFont.openFromFile("../Data/Pixel Emulator.otf");
	Font menuFont;
	menuFont.openFromFile("../Data/Pixel Emulator.otf");

	Texture backgroundTexture1;
	backgroundTexture1.loadFromFile("../Data/bg1.png");
	Texture backgroundTexture2;
	backgroundTexture2.loadFromFile("../Data/bg2.png");
	Texture backgroundTexture3;
	backgroundTexture3.loadFromFile("../Data/bg3.jpeg");
	Texture wallTex1;
	wallTex1.loadFromFile("../Data/brick1.png");
	Texture wallTex2;
	wallTex2.loadFromFile("../Data/brick2.png");
	Texture wallTex3;
	wallTex3.loadFromFile("../Data/brick3.png");

	Game SonicGame(backgroundTexture, menuFont, levelFont, backgroundTexture1, backgroundTexture2, backgroundTexture3, 10, wallTex1, wallTex2, wallTex3);

	SonicGame.gameLoop();

	return 0;
}