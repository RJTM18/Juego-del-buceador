#pragma once
#include "pch.h"
#include "Buceador.h"
#include "Pocima.h"

class JuegoGestor{
public:
	JuegoGestor(int WidthScreen, int HeightScreen) : widthScreen(WidthScreen), heightScreen(HeightScreen), buceador(nullptr) {};
	~JuegoGestor() {
		delete buceador;
		for (int i = 0; i <= (int)nuevasPocima.size() - 1; i++) delete nuevasPocima[i];
	};

	void createBuceador(int WidthSpriteSheet, int HeightSpriteSheet, int Columns, int Rows, int Scale, int X, int Y, int Speed);
	void drawBuceador(Graphics^ g, Bitmap^ buceador);
	void moveBuceador(Directions direction);

	void buceadorShoots();
	void ShootCreation();
	void AllShootMovement();
	void AllShootDrawing(Graphics^ g);

private:
	Buceador* buceador;
	std::vector<Pocima*> nuevasPocima;

	int widthScreen, heightScreen;

	//pocimas
	int speedPocima = 40;

};
