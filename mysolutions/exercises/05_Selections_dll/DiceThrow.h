#pragma once
#include "GameWidget.h"

#include <array>
#include <vector>
#include <memory>

#include "SelectionsApi.h"

class SELECTIONSDLL_API DiceThrow :
	public GameWidget
{
public:
	class Dices
	{
	public:
		Dices();
		~Dices();
		Bitmap *operator[](unsigned index);
	private:
		std::array<Bitmap *, 6> m_dices;
	};
	DiceThrow(std::shared_ptr<Dices> dices, int nbDice);
	~DiceThrow();
private:
	void ApplyBounds() override;
	void Tick(double deltaTime) override;
	void Draw(RECT r) override;
protected:
	POINT SizeHint(POINT sizehint) override;
private:
#pragma warning(push)
#pragma warning(disable:4251)
	int nbDices;

	std::vector<unsigned char> lastDraw;

	std::vector < unsigned > data;
	std::shared_ptr<Dices> m_dices;
#pragma warning(pop)
};

