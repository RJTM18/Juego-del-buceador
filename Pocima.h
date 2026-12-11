#pragma once
#include "Sprite.h"

class Pocima : public Sprite{
public:
	Pocima(int centerX, int centerY, int diameterPocima, int scale, int speed, int directionBuceador) : 
		Sprite(diameterPocima, diameterPocima, 1, 1, scale, 
			centerX - (int)(diameterPocima / 2), centerY - (int)(diameterPocima / 2), speed) {
		if (directionBuceador == 0)	dy = 1;		//abajo 
		if (directionBuceador == 1) dx = -1;	//izquierda
		if (directionBuceador == 2) dx = 1;		//derecha
		if (directionBuceador == 3) dy = -1;	//arriba
	};
	~Pocima() {};

	void move(int widthScreen, int heightScreen) {
		x += dx * speed;
		y += dy * speed;
	};

	bool IsOutOfScreen(int widthScreen, int heightScreen) {
		return x < 0 || x > widthScreen - widthFrame || y < 0 || y > heightFrame - heightFrame;
	};

	void drawPocima(Graphics^ g) {
		g->FillEllipse(Brushes::White, x, y, widthFrame, heightFrame);
		g->DrawEllipse(Pens::Black, x, y, widthFrame, heightFrame);
	};

private:

};

