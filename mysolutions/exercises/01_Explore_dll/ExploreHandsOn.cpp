#include "ExploreHandsOn.h"

ExploreHandsOn::ExploreHandsOn()
{
}

ExploreHandsOn::~ExploreHandsOn()
{
}

#define WIDTH  640
#define HEIGHT 480

void ExploreHandsOn::Initialize(GameSettings &gameSettings)
{
	this->EnableFps(true);
	gameSettings.SetWindowTitle(String("ExploreHandsOn - Anonymous, Maarten - Engineering"));
	gameSettings.SetWindowWidth(WIDTH);
	gameSettings.SetWindowHeight(HEIGHT);
	gameSettings.EnableConsole(false);
	gameSettings.EnableVSync(true);
	gameSettings.EnableAntiAliasing(false);
}

void ExploreHandsOn::Start()
{
}

void ExploreHandsOn::End()
{

}

void ExploreHandsOn::Tick(double deltaTime)
{
	auto *ge = GameEngine::GetSingleton();
}

void ExploreHandsOn::Draw(RECT rect)
{
	auto *const ge = GameEngine::GetSingleton();

	// Background
	//ge->DrawSolidBackground(COLOR{ 0, 0, 255 });


	// DrawString Demonstration
	ge->DrawString(String("... was here"), 200, 10);

	ge->SetColor(COLOR(0, 0, 255));
	ge->DrawString(String("DirectX"), 200, 40);
	ge->DrawString(String("OpenGL"), 200, 60);

	ge->DrawString(String("DirectX OpenGL"), 300, 40, 360, 90);

	ge->DrawString(String("DirectX Open-\nGL"), 400, 40, 460, 90);

	// Line
	ge->DrawLine(0, 10, 100, 20);

	// Triangle
	ge->DrawLine(20, 20, 100, 200);
	ge->DrawLine(100, 200, 20, 200);
	ge->DrawLine(20, 200, 20, 20);

	ge->DrawRect(20, 220, 120, 240);
	ge->DrawRect(140, 220, 160, 240);

	// Draw an ellipse
	// center point is at (70, 280)
	// x-center is 50, and y-radius is 25
	ge->DrawEllipse(70, 280, 50, 25);

	// Draw a circle
	// center is at position (160, 280)
	// diameter is 50 pixels
	ge->DrawEllipse(160, 280, 25, 25);

	// Draw in blue
	ge->SetColor(BLUE);
	ge->DrawRect(20, 320, 120, 370);
	ge->DrawEllipse(70, 420, 50, 25);
	// Draw in red
	ge->SetColor(RED);
	ge->FillRect(140, 320, 240, 370);
	ge->FillEllipse(190, 420, 50, 25);

	//Rounded rectangle
	ge->SetColor(BLACK);
	ge->DrawRoundedRect(300, 320, 500, 470, 40, 20);

	//Transparant colors
	ge->SetColor(COLOR{ 0, 0, 0 });
	ge->FillRect(300, 200, 450, 250);

	ge->SetColor(COLOR{ 255, 0, 0, 250 });
	ge->FillRect(300, 200, 350, 250);

	ge->SetColor(COLOR{ 255, 0, 0, 150 });
	ge->FillRect(350, 200, 400, 250);
}
