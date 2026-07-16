#pragma once
#include "ImprovedAbstractGame.h"

#include "MethodsApi.h"

class METHODSDLL_API MethodsHandsOn :
	public ImprovedAbstractGame
{
public:
	MethodsHandsOn();
	virtual ~MethodsHandsOn();

	void Initialize(GameSettings &gameSettings);
	void Start();
	void End();
	void Tick(double deltaTime);
	void Draw(RECT rect);
private:
	int Sum(int number1, int number2);
	Bitmap *m_BmpTarzanPtr;
	int m_TarzanFrame;
	double m_TarzanTime;
};

