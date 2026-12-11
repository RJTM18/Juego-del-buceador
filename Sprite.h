#pragma once
using namespace System::Drawing;

enum Directions { None, Up, Down, Left, Right };

class Sprite{
public:
	Sprite(int WidthSpriteSheet, int HeightSpriteSheet, int Columns, int Rows, int Scale, int X, int Y, int Speed) : widthSpriteSheet(WidthSpriteSheet), heightSpriteSheet(HeightSpriteSheet),
		columns(Columns), rows(Rows), 
		widthFrame((int)(WidthSpriteSheet / columns)), heightFrame((int)(HeightSpriteSheet / rows)), 
		scale(Scale), x(X), y(Y), speed(Speed),
		dx(0), dy(0), indexX(0), indexY(0) {};
	~Sprite() {};

	int getX() { return x; }
	int getY() { return y; }
	int getCentroX() { return x + (int)((widthFrame * scale) / 2); }
	int getCentroY() { return y + (int)((heightFrame * scale) / 2); }

	int getWidthFrame() { return widthFrame; }
	int getScale() { return scale; }
	int getindexY() { return indexY; } //manera numérica de saber la dirección del buscado

	void draw(Graphics^ g, Bitmap^ image) {
		Rectangle cut(indexX * widthFrame, indexY * heightFrame, widthFrame, heightFrame);
		Rectangle pasteDestiny(x, y, (int)(widthFrame * scale), (int)(heightFrame * scale));

		g->DrawImage(image, pasteDestiny, cut, GraphicsUnit::Pixel);
	};

	Rectangle getRectangle() {
		return Rectangle(x, y, widthFrame, heightFrame);
	};

protected:
	//sprite chart.
	int columns, rows;
	int widthSpriteSheet, heightSpriteSheet;
	int indexX, indexY;
	int widthFrame, heightFrame;
	int scale;

	//movement 
	int x, y;
	int dx, dy;
	int speed;

};
