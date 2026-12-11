#pragma once
#include "Sprite.h"

class Buceador : public Sprite {
public:
	Buceador(int WidthSpriteSheet, int HeightSpriteSheet, int Columns, int Rows, int Scale, int X, int Y, int Speed) :
		Sprite(WidthSpriteSheet, HeightSpriteSheet, Columns, Rows, Scale, X, Y, Speed), IsBuceadorShooting(false) {};
	~Buceador() {};

	bool getIsBuceadorShooting() { return IsBuceadorShooting; }

	void move(int widthScreen, int heightScreen, Directions direction) {
		dx = dy = 0;
		
		if (direction == Up)	dy = -1;
		if (direction == Down)  dy = 1;
		if (direction == Right) dx = 1;
		if (direction == Left)	dx = -1;

		x += speed * dx;
		y += speed * dy;

		//limits
		if (x < 0) x = 0;
		if (y < 0) y = 0;
		if (x > widthScreen - (widthFrame * scale)) x = widthScreen - (widthFrame * scale);
		if (y > heightScreen - (heightFrame * scale)) y = heightScreen - (heightFrame * scale);

		animateWalking(direction);
	};

	void animateWalking(Directions direction) {
		if (direction == Up)	indexY = 3;
		if (direction == Down)  indexY = 0;
		if (direction == Right) indexY = 2;
		if (direction == Left)	indexY = 1;

		if (direction != None) {
			indexX++;
			if (indexX >= columns) indexX = 0;
		}
	};

	void Shoot() { 
		IsBuceadorShooting = true;
	};

private:
	bool IsBuceadorShooting;
};
