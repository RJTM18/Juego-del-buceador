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

void JuegoGestor::buceadorShoots() {
	buceador->Shoot();

	if (buceador->getIsBuceadorShooting()) JuegoGestor::ShootCreation();
};

void JuegoGestor::ShootCreation() {
	nuevasPocima.push_back(new Pocima(
		buceador->getCentroX(), 
		buceador->getCentroY(), 
		buceador->getWidthFrame(), //de la misma anchura que buceador 
		buceador->getScale(), 
		speedPocima, 
		buceador->getindexY()  //manera numerica de indicar direccion
	));
};

void JuegoGestor::AllShootMovement() {
	if (nuevasPocima.empty()) return;

	for (int i = 0; i < (int)nuevasPocima.size(); i++) {
		nuevasPocima[i]->move(widthScreen, heightScreen);

		if (nuevasPocima[i]->IsOutOfScreen(widthScreen, heightScreen)) { 
			delete nuevasPocima[i];
			nuevasPocima.erase(nuevasPocima.begin() + 1);
		}
	}
};

void JuegoGestor::AllShootDrawing(Graphics^ g) {
	if (nuevasPocima.empty()) return;

	for (int i = 0; i < (int)nuevasPocima.size(); i++) {
		nuevasPocima[i]->drawPocima(g);
	}
};