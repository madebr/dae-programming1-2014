#include <GameWinMain.h>

#include "All.h"

#include <AbstractGameFactory.h>
#include "ObjectiveWidget.h"

HINSTANCE dllHinstance = nullptr;

typedef AGFactory *(*get_factory_ptr)();

All::All()
{
}

All::~All()
{
}

#define WIDTH  640
#define HEIGHT 480

void All::Initialize(GameSettings &gameSettings)
{
	this->EnableFps(true);
	gameSettings.SetWindowTitle(String("All - Anonymous, Maarten - Engineering"));
	gameSettings.SetWindowWidth(WIDTH);
	gameSettings.SetWindowHeight(HEIGHT);
	gameSettings.EnableConsole(false);
	gameSettings.EnableVSync(true);
	gameSettings.EnableAntiAliasing(false);
}

void All::Start()
{
	COLOR bg{ WHITE };

	GameWidgetLayout *layout = new HGameWidgetLayout;
	layout->SetOuterBounds(POINT{ 0, 0 }, POINT{ WIDTH, HEIGHT });
	layout->SetBorder(10);
	layout->SetInnerBorder(10);

	GameWidgetLayout *layout1 = new VGameWidgetLayout;
	layout1->SetInnerBorder(10);
	auto *obj1 = new ObjectiveWidget(this, String("Explore"), String("01_Explore.dll"));
	layout1->AppendGameWidget(obj1);
	auto *obj2 = new ObjectiveWidget(this, String("Variables"), String("02_Variables.dll"));
	layout1->AppendGameWidget(obj2);
	auto *obj3 = new ObjectiveWidget(this, String("Objects"), String("03_Objects.dll"));
	layout1->AppendGameWidget(obj3);
	auto *obj4 = new ObjectiveWidget(this, String("Strings"), String("04_Strings.dll"));
	layout1->AppendGameWidget(obj4);

	layout->AppendGameWidget(layout1);

	GameWidgetLayout *layout2 = new VGameWidgetLayout;
	layout2->SetInnerBorder(10);
	auto *obj5 = new ObjectiveWidget(this, String("Selections"), String("05_Selections.dll"));
	layout2->AppendGameWidget(obj5);
	auto *obj6 = new ObjectiveWidget(this, String("Iterations"), String("06_Iterations.dll"));
	layout2->AppendGameWidget(obj6);
	auto *obj7 = new ObjectiveWidget(this, String("Methods"), String("07_Methods.dll"));
	layout2->AppendGameWidget(obj7);
	auto *obj8 = new ObjectiveWidget(this, String("Methods Adanced"), String("08_MethodsAdv.dll"));
	layout2->AppendGameWidget(obj8);

	layout->AppendGameWidget(layout2);

	this->AppendGameWidget(layout);
}

void All::End()
{
}

void All::StartDll(String dll)
{
	auto *const ge = GameEngine::GetSingleton();
	if (dllHinstance)
	{
		ge->MessageBox(String("There is already a dll queued for execution!"));
		return;
	}
	const TCHAR *dllStr = dll.C_str();
	HINSTANCE hDll = LoadLibrary(dllStr);
	if (hDll)
	{
		dllHinstance = hDll;
		get_factory_ptr get_factory = (get_factory_ptr)GetProcAddress(dllHinstance, "GetFactory");
		if (!get_factory)
			ge->MessageBox(String("Unable to find GetFactory, but try anyway."));
		ge->QuitGame();
	}
	else
	{
		ge->MessageBox(String("Unable to load \"") + String(dllStr) + String("\"."));
	}
}

void All::Tick(double deltaTime)
{
}

void All::Draw(RECT rect)
{
}

class AllFactory : public AGFactory
{
public:
private:
	virtual AbstractGame *getAbstractGame(unsigned index);
	virtual unsigned getNbGames() const;
};

AbstractGame *AllFactory::getAbstractGame(unsigned index)
{
	if (index == 0)
		return new All;
	else
		return nullptr;
}

unsigned AllFactory::getNbGames() const
{
	return 1;
}

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, PSTR szCmdLine, int iCmdShow)
{
	int res = 0;
	do {
		dllHinstance = nullptr;
		auto *factory = new AllFactory;
		res |= Main(hInstance, hPrevInstance, szCmdLine, iCmdShow, factory);
		delete factory;
		if (dllHinstance)
		{
			get_factory_ptr get_factory = (get_factory_ptr)GetProcAddress(dllHinstance, "GetFactory");
			if (get_factory)
			{
				auto *fact2 = get_factory();
				res |= Main(hInstance, hPrevInstance, szCmdLine, iCmdShow, fact2);
				delete fact2;
			}
			FreeLibrary(dllHinstance);
		}
	} while (dllHinstance);
	return res;
}
