#include "pch.h"
#include "JuegoGestor.h"

void JuegoGestor::createBuceador(int WidthSpriteSheet, int HeightSpriteSheet, int Columns, int Rows, int Scale, int X, int Y, int Speed) {
	buceador = new Buceador(WidthSpriteSheet, HeightSpriteSheet, Columns, Rows, Scale, X, Y, Speed);
};

void JuegoGestor::drawBuceador(Graphics^ g, Bitmap^ ImgBuceador) {
	buceador->draw(g, ImgBuceador);
};

void JuegoGestor::moveBuceador(Directions direction) {
	buceador->move(widthScreen, heightScreen, direction);
};