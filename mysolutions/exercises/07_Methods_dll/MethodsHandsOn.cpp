#include "MethodsHandsOn.h"

#include "MethodsResource.h"
#include "Methods.h"

MethodsHandsOn::MethodsHandsOn() :
m_BmpTarzanPtr(nullptr),
m_TarzanFrame(0),
m_TarzanTime(0.)
{
}

MethodsHandsOn::~MethodsHandsOn()
{
}

#define WIDTH  150
#define HEIGHT 190

void MethodsHandsOn::Initialize(GameSettings &gameSettings)
{
	this->EnableFps(true);
	gameSettings.SetWindowTitle(String("MethodsHandsOn - Anonymous, Maarten - Engineering"));
	gameSettings.SetWindowWidth(WIDTH);
	gameSettings.SetWindowHeight(HEIGHT);
	gameSettings.EnableConsole(false);
	gameSettings.EnableVSync(true);
	gameSettings.EnableAntiAliasing(false);
}

void MethodsHandsOn::Start()
{
	m_BmpTarzanPtr = new Bitmap(GetMethodsHinstance(), IDB_TARZAN);


}

int MethodsHandsOn::Sum(int number1, int number2)
{
	int sum = number1 + number2;
	OutputDebugString(String("The sum of ") + String(number1)
		+ String(" and ") + String(number2)
		+ String(" is ") + String(sum) + String("\n"));
	return sum;
}

void MethodsHandsOn::End()
{
	delete m_BmpTarzanPtr;
}

void MethodsHandsOn::Tick(double deltaTime)
{
	m_TarzanTime += deltaTime;
	OutputDebugString(String(m_TarzanTime, 4)
		+ String(" - ") + String(m_TarzanFrame) + String("\n"));
	if (m_TarzanTime > 1 / 12.)
	{
		// Go to next frame
		m_TarzanFrame = ++m_TarzanFrame % 8;

		// Only keep the remaining time
		m_TarzanTime -= 1 / 12.;
	}

	auto const *ge = GameEngine::GetSingleton();
}

void MethodsHandsOn::Draw(RECT rect)
{
	Sum(50, 30);
	Sum(40, 20);
	Sum(70, 100);
	auto *ge = GameEngine::GetSingleton();

	int x = 10, y = 10, dy = 15;

	int result = Sum(1, 2);

	// Draz tarzan
	int frameWidth = m_BmpTarzanPtr->GetWidth() / 8;
	int frameHeight = m_BmpTarzanPtr->GetHeight();
	RECT tarzanRect;
	tarzanRect.left = m_TarzanFrame * frameWidth;
	tarzanRect.right = tarzanRect.left + frameWidth;
	tarzanRect.top = 0;
	tarzanRect.bottom = frameHeight;

	y += dy;
	ge->DrawBitmap(m_BmpTarzanPtr, x, y, tarzanRect);

	ge->DrawString(String(result), x, y);

	y += dy;
	ge->DrawString(String(Sum(3, 4)), x, y);

	result = Sum(Sum(5, 6), Sum(8, 9));

	y += dy;
	ge->DrawString(String(result), x, y);
}
