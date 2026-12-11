#pragma once
#include "JuegoGestor.h"

namespace Juegodelbuceador {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;
	using namespace System::IO;

	/// <summary>
	/// Summary for FrmGame
	/// </summary>
	public ref class FrmGame : public System::Windows::Forms::Form {
	public:
		FrmGame(void) {
			InitializeComponent();
			gestor = nullptr;
			keyPressed = None;
		};

	protected:
		~FrmGame() {
			if (components) { delete components; }
			if (gestor != nullptr) delete gestor;
		};

	private:
		Bitmap^ buceador;
		Bitmap^ fondoNivel1;

		JuegoGestor* gestor;

		Directions keyPressed;

	private: System::Windows::Forms::Panel^ pnlSprite;
	private: System::Windows::Forms::Timer^ Timer;
	private: System::ComponentModel::IContainer^ components;

#pragma region Windows Form Designer generated code
		/// <summary>
		/// Required method for Designer support - do not modify
		/// the contents of this method with the code editor.
		/// </summary>
		void InitializeComponent(void)
		{
			this->components = (gcnew System::ComponentModel::Container());
			this->pnlSprite = (gcnew System::Windows::Forms::Panel());
			this->Timer = (gcnew System::Windows::Forms::Timer(this->components));
			this->SuspendLayout();
			// 
			// pnlSprite
			// 
			this->pnlSprite->Dock = System::Windows::Forms::DockStyle::Fill;
			this->pnlSprite->Location = System::Drawing::Point(0, 0);
			this->pnlSprite->Name = L"pnlSprite";
			this->pnlSprite->Size = System::Drawing::Size(1480, 417);
			this->pnlSprite->TabIndex = 0;
			// 
			// Timer
			// 
			this->Timer->Tick += gcnew System::EventHandler(this, &FrmGame::Timer_tick);
			// 
			// FrmGame
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(6, 13);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = System::Drawing::Size(1480, 417);
			this->Controls->Add(this->pnlSprite);
			this->Name = L"FrmGame";
			this->Text = L"FrmGame";
			this->WindowState = System::Windows::Forms::FormWindowState::Maximized;
			this->Load += gcnew System::EventHandler(this, &FrmGame::FrmGame_load);
			this->KeyDown += gcnew System::Windows::Forms::KeyEventHandler(this, &FrmGame::FrmGame_keyDown);
			this->KeyUp += gcnew System::Windows::Forms::KeyEventHandler(this, &FrmGame::FrmGame_keyUp);
			this->ResumeLayout(false);

		}
#pragma endregion
		private: Bitmap^ cargarImagen(String^ ubicacionImagen);

		private: System::Void FrmGame_load(System::Object^ sender, System::EventArgs^ e) {
			if (pnlSprite->Width <= 0 || pnlSprite->Height <= 0) return;
			gestor = new JuegoGestor(pnlSprite->Width, pnlSprite->Height);

			buceador = cargarImagen("Sprite\\buzo.png");
			fondoNivel1 = cargarImagen("Sprite\\fondo_escenario1.png");

			gestor->createBuceador(
				buceador->Width,
				buceador->Height,
				/* columns */ 4,
				/* rows */ 4,
				/* scale */ 2,
				pnlSprite->Width / 2,
				0,
				60
			);

			Timer->Enabled = true;
		};

		private: System::Void Timer_tick(System::Object^ sender, System::EventArgs^ e) {
			if (gestor == nullptr) return;

			gestor->moveBuceador(keyPressed);
			gestor->AllShootMovement();

			//canvas
			Graphics^ canvas = pnlSprite->CreateGraphics();
			BufferedGraphics^ buffer = BufferedGraphicsManager::Current->Allocate(canvas, pnlSprite->ClientRectangle);
			buffer->Graphics->DrawImage(fondoNivel1, 0, 0, pnlSprite->Width, pnlSprite->Height);

			gestor->drawBuceador(buffer->Graphics, buceador);
			gestor->AllShootDrawing(buffer->Graphics);
			buffer->Render(canvas);

			delete buffer;
			delete canvas;
		};

		private: System::Void FrmGame_keyDown(System::Object^ sender, System::Windows::Forms::KeyEventArgs^ e) {
			if (e->KeyCode == Keys::Up || e->KeyCode == Keys::W)	keyPressed = Directions::Up;
			if (e->KeyCode == Keys::Down || e->KeyCode == Keys::S)	keyPressed = Directions::Down;
			if (e->KeyCode == Keys::Left || e->KeyCode == Keys::A)	keyPressed = Directions::Left;
			if (e->KeyCode == Keys::Right || e->KeyCode == Keys::D) keyPressed = Directions::Right;
			if (e->KeyCode == Keys::Space) gestor->buceadorShoots();
		};

		private: System::Void FrmGame_keyUp(System::Object^ sender, System::Windows::Forms::KeyEventArgs^ e) {
			if (e->KeyCode == Keys::Up || e->KeyCode == Keys::W)	if (keyPressed == Directions::Up)		{ keyPressed = Directions::None; }
			if (e->KeyCode == Keys::Down || e->KeyCode == Keys::S)	if (keyPressed == Directions::Down)		{ keyPressed = Directions::None; }
			if (e->KeyCode == Keys::Left || e->KeyCode == Keys::A)	if (keyPressed == Directions::Left)		{ keyPressed = Directions::None; }
			if (e->KeyCode == Keys::Right || e->KeyCode == Keys::D) if (keyPressed == Directions::Right)	{ keyPressed = Directions::None; }
		};
	};
}
