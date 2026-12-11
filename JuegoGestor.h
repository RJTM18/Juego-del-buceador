#pragma once
#include "Buceador.h"

class JuegoGestor{
public:
	JuegoGestor(int WidthScreen, int HeightScreen) : widthScreen(WidthScreen), heightScreen(HeightScreen), buceador(nullptr) {};
	~JuegoGestor() {};

	void createBuceador(int WidthSpriteSheet, int HeightSpriteSheet, int Columns, int Rows, int Scale, int X, int Y, int Speed);
	void drawBuceador(Graphics^ g, Bitmap^ buceador);
	void moveBuceador(Directions direction);

private:
	Buceador* buceador;

	int widthScreen, heightScreen;
};
