//-----------------------------------------------------------------
// Game Engine Object
// C++ Source - GameEngine.cpp - version v2_14 sept 2014 
// Copyright DAE Programming Team
// http://www.digitalartsandentertainment.be/
//-----------------------------------------------------------------

//-----------------------------------------------------------------
// Include Files
//-----------------------------------------------------------------
#include "GameEngine.h"

#define _USE_MATH_DEFINES	// necessary for including (among other values) PI  - see math.h
#include <assert.h>
#include <float.h>
#include <math.h>			// used in various draw methods
#include <stdio.h>
#include <tchar.h>			// used for unicode strings
#include <io.h>
#include <iostream>			
#include <iomanip>
#include <fstream>
#include <memory.h>

#include <algorithm>
#include <exception>

using namespace std;
using namespace D2D1;


#pragma optimize( "g", on )
//-----------------------------------------------------------------
// Static Variable Initialization
//-----------------------------------------------------------------
GameEngine* GameEngine::m_GameEnginePtr = nullptr;

//-----------------------------------------------------------------
// Windows Functions
//-----------------------------------------------------------------
LRESULT WINAPI WndProc(HWND hWindow, UINT msg, WPARAM wParam, LPARAM lParam)
{
	// Route all Windows messages to the game engine
	return GameEngine::GetSingleton()->HandleEvent(hWindow, msg, wParam, lParam);
}

//-----------------------------------------------------------------
// GameEngine Constructor(s)/Destructor
//-----------------------------------------------------------------
GameEngine::GameEngine() :	m_hInstance(0), 
	m_hWindow(NULL),
	m_bSleep(true),	
	m_bPaintingAllowed(true), //changed in june 2014
	m_iWidth(0), m_iHeight(0),
	m_wSmallIcon(0), m_wIcon(0), m_dKeybThreadID(0),
	m_GamePtr(nullptr),
	m_D2DFactoryPtr(nullptr),
	m_WICFactoryPtr(nullptr),
	m_RenderTargetPtr(nullptr),
	m_DWriteFactoryPtr(nullptr),
	m_GameTickTimerPtr(nullptr),
	m_bInitialized(false),
	m_ColorBrushPtr(nullptr),
	m_AntialiasMode(D2D1_ANTIALIAS_MODE_ALIASED),
	m_BitmapInterpolationMode(D2D1_BITMAP_INTERPOLATION_MODE_LINEAR),
	m_DefaultFontPtr(nullptr), 
	m_UserFontPtr(nullptr),
	m_ConsoleHandle(NULL),
	m_bVSync(true),
	m_InputPtr(nullptr),
	m_GUIPtrArr(new std::vector<GUIBase *>)
{
	//m_MousePosition = POINT();

	// Seed the random number generator
	srand(static_cast<unsigned>(GetTickCount64()));

	// Initialize Direct2D system
	HRESULT hr = CoInitialize(0);
	if (FAILED(hr))
		throw runtime_error("CoInitialize failed");
	CreateDeviceIndependentResources();

	m_DefaultFontPtr = new Font(GetDWriteFactory(), String("Consolas"), 12);
	m_UserFontPtr = m_DefaultFontPtr;


	m_InputPtr = new InputManager();
	// Start up the keyboard thread
	//m_hKeybThread = CreateThread(NULL, NULL, (LPTHREAD_START_ROUTINE) ::KeybThreadProc, this, NULL, &m_dKeybThreadID);
}

GameEngine::~GameEngine()
{

	//Free the console
	if(m_ConsoleHandle)
	{
		FreeConsole();
		m_ConsoleHandle = NULL;
	}

	delete m_InputPtr;
	delete m_GameTickTimerPtr;
	delete m_GamePtr;
	delete m_DefaultFontPtr;
	delete m_GUIPtrArr;

	//Direct2D Device dependent related stuff
	DiscardDeviceResources();

	//Direct2D Device independent related stuff
	m_DWriteFactoryPtr->Release();
	m_WICFactoryPtr->Release();
	m_D2DFactoryPtr->Release();

	CoUninitialize();
}

//-----------------------------------------------------------------
// Game Engine Static Methods
//-----------------------------------------------------------------
GameEngine* GameEngine::GetSingleton()
{
	if (m_GameEnginePtr == nullptr) m_GameEnginePtr = new GameEngine();
	return m_GameEnginePtr;
}

GameEngine *GameEngine::SetGame(AbstractGame* gamePtr)
{
	if (m_GamePtr)
		delete m_GamePtr;
	m_GamePtr = gamePtr;
	return this;
}

//-----------------------------------------------------------------
// Game Engine General Methods
//-----------------------------------------------------------------
void GameEngine::SetTitle(const String& titleRef)
{
	m_Title = titleRef;
}

#include <thread>

int GameEngine::Run(HINSTANCE hInstance, int iCmdShow)
{
	// create the game engine object, exit if failure
	if (GameEngine::GetSingleton() == nullptr) return false;

	// set the instance member variable of the game engine
	GameEngine::GetSingleton()->SetInstance(hInstance);

	//Initialize the high precision timers
	m_GameTickTimerPtr = new StopWatch();
	m_GameTickTimerPtr->Reset();

	// Inputmanager
	m_InputPtr->Initialize();

	// Game Initialization
	GameSettings gameSettings;
	m_GamePtr->GameInitialize(gameSettings);
	ApplyGameSettings(gameSettings);

	// Open the window
	if (!GameEngine::GetSingleton()->RegisterWindowClass())
	{
		MessageBoxA(NULL, "Register class failed", "error", MB_OK);
		return false;
	}
	if (!GameEngine::GetSingleton()->OpenWindow(iCmdShow))
	{
		MessageBoxA(NULL, "Open window failed", "error", MB_OK);
		return false;
	}

	// Initialize the Graphics Engine
	CreateDeviceResources();

	// User defined functions for start of the game
	m_GamePtr->GameStart(); 

	// Enter the main message loop
	MSG msg={};

	while(msg.message != WM_QUIT)
	{
		if (PeekMessage(&msg, NULL, 0, 0, PM_REMOVE))
		{			
			TranslateMessage(&msg);
			DispatchMessage(&msg);
		}
		else
		{
			// Make sure the game engine isn't sleeping
			if (m_bSleep == false )
			{
				// Check the state of keyboard and mouse
				m_InputPtr->Update();

				double tickTimeNow = m_GameTickTimerPtr->GetGameTime();
				m_GameTickTimerPtr->Reset();

				//Limit tickTimeNow to prevent physics explosion after breakpoint or at first tick
				if(tickTimeNow > 0.05) tickTimeNow=0.05;

				//tick GUI -> for blinking caret
				GUITick(tickTimeNow);
				// Call the Game Tick method
				m_GamePtr->GameTick(tickTimeNow);
				// Draw the game
				ExecuteDirect2DPaint();
			}
			else WaitMessage(); // if the engine is sleeping or the game loop isn't supposed to run, wait for the next windows message.
		}
	}
	// User defined code for exiting the game
	m_GamePtr->GameEnd();
	// Unregister the window class
	unsigned unregSuccess = UnregisterClass(m_Title.C_str(), m_hInstance);
	// Delete the game engine
	delete GameEngine::GetSingleton();
	m_GameEnginePtr = nullptr;//static pointer

	return msg.wParam | (unregSuccess ? 0 : unregSuccess);
}

void GameEngine::ExecuteDirect2DPaint()
{
	D2DBeginPaint();
	RECT usedClientRect = {0, 0, GetWidth(), GetHeight()};
	m_bPaintingAllowed = true;
	m_GamePtr->GamePaint(usedClientRect);

	//Paint the buttons and textboxes
	GUIPaint();
	GUIConsumeEvents();

	m_bPaintingAllowed = false;
	bool result = D2DEndPaint();
	if (!result) PostMessage(GameEngine::GetWindow(), WM_DESTROY, 0, 0);
}

bool GameEngine::RegisterWindowClass()
{
	WNDCLASSEX wndclass;

	// Create the window class for the main window
	wndclass.cbSize = sizeof(wndclass);
	wndclass.style = CS_HREDRAW | CS_VREDRAW;
	wndclass.lpfnWndProc = WndProc;
	wndclass.cbClsExtra = 0;
	wndclass.cbWndExtra = 0;
	wndclass.hInstance = m_hInstance;
	wndclass.hIcon = LoadIcon(m_hInstance, MAKEINTRESOURCE(GetIcon()));
	wndclass.hIconSm = LoadIcon(m_hInstance, MAKEINTRESOURCE(GetSmallIcon()));
	wndclass.hCursor = LoadCursor(NULL, IDC_ARROW);
	wndclass.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
	wndclass.lpszMenuName = NULL;
	wndclass.lpszClassName = m_Title.C_str();

	// Register the window class
	if (!RegisterClassEx(&wndclass)) return false;
	return true;
}

bool GameEngine::OpenWindow(int iCmdShow)
{
	// Calculate the window size and position based upon the game size
	DWORD windowStyle = WS_POPUPWINDOW | WS_CAPTION | WS_MINIMIZEBOX | WS_CLIPCHILDREN;
	RECT R = { 0, 0, m_iWidth, m_iHeight };
	AdjustWindowRect(&R, windowStyle, false);
	int iWindowWidth  = R.right - R.left;
	int iWindowHeight = R.bottom - R.top;
	int iXWindowPos = (GetSystemMetrics(SM_CXSCREEN) - iWindowWidth) / 2;
	int iYWindowPos = (GetSystemMetrics(SM_CYSCREEN) - iWindowHeight) / 2;

	m_hWindow = CreateWindow(m_Title.C_str(), m_Title.C_str(), 
		windowStyle, 
		iXWindowPos, iYWindowPos, iWindowWidth,
		iWindowHeight, NULL, NULL, m_hInstance, NULL);

	if (!m_hWindow) return false;

	// Show and update the window
	ShowWindow(m_hWindow, iCmdShow);
	UpdateWindow(m_hWindow);

	return true;
}

void GameEngine::QuitGame()
{
	DestroyWindow(GetWindow());
	//PostMessage(GameEngine::GetWindow(), WM_DESTROY, 0, 0);
}

void GameEngine::MessageBox(const String &text) const
{
	if (sizeof(TCHAR) == 2)	MessageBoxW(GetWindow(), (wchar_t*)text.C_str(), (wchar_t*)m_Title.C_str(), MB_ICONEXCLAMATION | MB_OK);
	else MessageBoxA(GetWindow(), (char*)text.C_str(), (char*)m_Title.C_str(), MB_ICONEXCLAMATION | MB_OK);
}

void GameEngine::ConsoleCreate()
{
	if(m_ConsoleHandle==NULL && AllocConsole())
	{
		//get the console handle
		m_ConsoleHandle = GetStdHandle(STD_OUTPUT_HANDLE);
		//set new console title
		SetConsoleTitle((String("Console ")+m_Title).C_str());
		// STDOUT redirection
		auto ConHandle = _open_osfhandle(PtrToLong(m_ConsoleHandle), 0x4000);
		auto fp = _fdopen(ConHandle, "w");
		*stdout = *fp;
		setvbuf(stdout, NULL, _IONBF, 0);
	}
}

void GameEngine::ConsoleSetForeColor(bool red, bool green, bool blue, bool intensity)
{
	//retrieve current color settings
	CONSOLE_SCREEN_BUFFER_INFO buffer = {};
	GetConsoleScreenBufferInfo(m_ConsoleHandle, &buffer);

	//copy the background color attributes
	WORD wAttributes = buffer.wAttributes & (BACKGROUND_RED | BACKGROUND_GREEN | BACKGROUND_BLUE | BACKGROUND_INTENSITY) ;
	//set the fore color attributes
	if(red) wAttributes |= FOREGROUND_RED;
	if(green) wAttributes |= FOREGROUND_GREEN;
	if(blue) wAttributes |= FOREGROUND_BLUE;
	if(intensity) wAttributes |= FOREGROUND_INTENSITY;
	//set the new color attributes to the console
	SetConsoleTextAttribute(m_ConsoleHandle, wAttributes);
}
void GameEngine::ConsoleSetBackColor(bool red, bool green, bool blue, bool intensity)
{
	//retrieve current color settings
	CONSOLE_SCREEN_BUFFER_INFO buffer = {};
	GetConsoleScreenBufferInfo(m_ConsoleHandle, &buffer);

	//copy the fore color attributes
	WORD wAttributes = buffer.wAttributes & (FOREGROUND_RED|FOREGROUND_GREEN|FOREGROUND_BLUE|FOREGROUND_INTENSITY) ;
	//set the back color attributes
	if(red) wAttributes |= BACKGROUND_RED;
	if(green) wAttributes |= BACKGROUND_GREEN;
	if(blue) wAttributes |= BACKGROUND_BLUE;
	if(intensity) wAttributes |= BACKGROUND_INTENSITY;
	//set the new color attributes to the console
	SetConsoleTextAttribute(m_ConsoleHandle, wAttributes);
}

void GameEngine::ConsoleSetCursorPosition(int column, int row)
{
	//cool trick to avoid the use of the lettersX andY on COORD --> those are not compatible with the renaming used in the template classesXandY class templates
	struct coord {
		SHORT column;
		SHORT row;
	} ;
	union MyUnion
	{
		coord cursorPosition;
		COORD COORD;
	}myUnion;

	myUnion.cursorPosition.column = (SHORT)column;
	myUnion.cursorPosition.row = (SHORT)row;
	SetConsoleCursorPosition(m_ConsoleHandle, myUnion.COORD);
}

void GameEngine::ConsolePrintString(const String& textRef)
{
#ifdef _UNICODE
	std::wcout << textRef.C_str() << std::endl;
#else
	std::cout << text.C_str() << std::endl;
#endif
}

//void GameEngine::ConsolePrintString(string text)
//{
//#ifdef _UNICODE
//	wstring wstr(text.begin(), text.end());
//	std::wcout << wstr << std::endl;
//#else
//	std::cout << text << std::endl;
//#endif
//}

void GameEngine::ConsolePrintString(const String& textRef, int column, int row)
{
	ConsoleSetCursorPosition(column,  row);
	ConsolePrintString(textRef);
}

//void GameEngine::ConsolePrintString(string text, int column, int row) 
//{
//	ConsoleSetCursorPosition(column,  row);
//	ConsolePrintString(text);
//}

void GameEngine::ConsoleClear() const
{
	system("cls");
}

void GameEngine::SetInstance(HINSTANCE hInstance) 
{ 
	m_hInstance = hInstance; 
}

void GameEngine::SetWindow(HWND hWindow) 
{ 
	m_hWindow = hWindow; 
}

void GameEngine::Resize(unsigned x, unsigned y)
{
	m_iWidth = x; m_iHeight = y;
	if (m_hWindow)
	{
		int iXWindowPos = (GetSystemMetrics(SM_CXSCREEN) - m_iWidth) / 2;
		int iYWindowPos = (GetSystemMetrics(SM_CYSCREEN) - m_iHeight) / 2;
		SetWindowPos(m_hWindow, nullptr, iXWindowPos, iYWindowPos, x, y, SWP_NOZORDER | SWP_NOACTIVATE);
	}
	if (m_RenderTargetPtr)
		m_RenderTargetPtr->Resize(D2D1_SIZE_U{ static_cast<UINT32>(m_iWidth), static_cast<UINT32>(m_iHeight) });
}

bool GameEngine::CanIPaint() const
{
	if (m_bPaintingAllowed) return true;
	else
	{
#ifdef _DEBUG
		MessageBoxA(NULL, "Painting from outside the GamePaint()...\n\nYOU SHALL NOT PASS!!!", "GameEngine says NO", MB_OK);	
#endif
		return false;
	}
}

void GameEngine::SetColor(COLOR color)
{
	m_ColorBrushPtr->SetColor(D2D1::ColorF((FLOAT)(color.red/255.0), (FLOAT)(color.green/255.0), (FLOAT)(color.blue/255.0), (FLOAT)(color.alpha/255.0)));
}

COLOR GameEngine::GetColor()
{
	D2D1_COLOR_F dColor = m_ColorBrushPtr->GetColor();
	return COLOR((unsigned char)(dColor.r*255), (unsigned char)(dColor.g*255),(unsigned char)(dColor.b*255),(unsigned char)(dColor.a*255));
}

bool GameEngine::DrawSolidBackground(COLOR backgroundColor)
{
	if (!CanIPaint()) return false;

	m_RenderTargetPtr->Clear(D2D1::ColorF((FLOAT)(backgroundColor.red / 255.0), (FLOAT)(backgroundColor.green / 255.0), (FLOAT)(backgroundColor.blue / 255.0), (FLOAT)(backgroundColor.alpha)));

	return true;
}

bool GameEngine::DrawLine(int x1, int y1, int x2, int y2)
{
	return DrawLine(DOUBLE2(x1, y1), DOUBLE2(x2, y2), 1.0);
}

bool GameEngine::DrawLine(POINT p1, POINT p2)
{
	return DrawLine(DOUBLE2(p1.x, p1.y), DOUBLE2(p2.x, p2.y), 1.0);
}

bool GameEngine::DrawLine(DOUBLE2 p1, DOUBLE2 p2, double strokeWidth)
{
	if (!CanIPaint()) return false;
	m_RenderTargetPtr->DrawLine(Point2F((FLOAT) p1.x , (FLOAT) p1.y), Point2F((FLOAT) p2.x,(FLOAT) p2.y), m_ColorBrushPtr, (FLOAT) strokeWidth);

	return true;
}

bool GameEngine::DrawPolygon(const std::vector<POINT>& ptsArr, unsigned int count, bool close)
{
	if (!CanIPaint()) return false;
	//unsigned int count = ptsArr.size();
	//do not draw an empty polygon
	if(count<2)return false;

	for (unsigned int countLoop = 0; countLoop < count - 1; ++countLoop)
	{
		DrawLine(ptsArr[countLoop].x, ptsArr[countLoop].y, ptsArr[countLoop + 1].x, ptsArr[countLoop + 1].y);
	}
	if (close)
	{
		DrawLine(ptsArr[0].x, ptsArr[0].y, ptsArr[count - 1].x, ptsArr[count - 1].y);
	}

	return true;
}

bool GameEngine::DrawPolygon(const std::vector<DOUBLE2>& ptsArr, unsigned int count, bool close, double strokeWidth)
{
	if (!CanIPaint()) return false;
	//unsigned int count = ptsArr.size();

	//do not draw an empty polygon
	if(count<2)return false;

	for (unsigned int countLoop = 0; countLoop < count - 1; ++countLoop)
	{
		DrawLine(ptsArr[countLoop], ptsArr[countLoop + 1], strokeWidth);
	}
	if (close)
	{
		DrawLine(ptsArr[0], ptsArr[count - 1], strokeWidth);
	}

	return true;
}

bool GameEngine::FillPolygon(const std::vector<POINT>& ptsArr, unsigned int count)
{
	if(!CanIPaint()) return false;
	//unsigned int count = ptsArr.size();

	//do not fill an empty polygon
	if(count<2)return false;

	// Create path geometry
	ID2D1PathGeometry *geometryPtr = nullptr;
	HRESULT hr = m_D2DFactoryPtr->CreatePathGeometry(&geometryPtr);
	if( FAILED(hr) )
	{
		if (geometryPtr)
			geometryPtr->Release();
		GameEngine::GetSingleton()->MessageBox(String("Failed to create path geometry"));
		return false;
	}

	// Write to the path geometry using the geometry sink.
	ID2D1GeometrySink* geometrySinkPtr = nullptr;
	hr = geometryPtr->Open(&geometrySinkPtr);
	if( FAILED(hr) )
	{
		if (geometrySinkPtr)
			geometrySinkPtr->Release();
		geometryPtr->Release();
		GameEngine::GetSingleton()->MessageBox(String("Failed to open path geometry"));
		return false;
	}
	if (SUCCEEDED(hr))
	{
		geometrySinkPtr->BeginFigure(
			D2D1::Point2F((FLOAT) ptsArr[0].x, (FLOAT) ptsArr[0].y),
			D2D1_FIGURE_BEGIN_FILLED
			);

		for (unsigned int i = 0; i<count; ++i)
		{
			geometrySinkPtr->AddLine(D2D1::Point2F((FLOAT) ptsArr[i].x, (FLOAT) ptsArr[i].y));
		}

		geometrySinkPtr->EndFigure(D2D1_FIGURE_END_CLOSED);

		hr = geometrySinkPtr->Close();
		geometrySinkPtr->Release();
	}
	if(SUCCEEDED(hr))
	{
		m_RenderTargetPtr->FillGeometry(geometryPtr, m_ColorBrushPtr);
		geometryPtr->Release();
		return true;
	}

	geometryPtr->Release();
	return false;
}

bool GameEngine::FillPolygon(const std::vector<DOUBLE2>& ptsArr, unsigned int count)
{
	if(!CanIPaint())return false;
	//unsigned int count = ptsArr.size();

	//do not fill an empty polygon
	if(count<2)return false;

	// Create path geometry
	ID2D1PathGeometry *geometryPtr = nullptr;
	HRESULT hr = m_D2DFactoryPtr->CreatePathGeometry(&(geometryPtr));
	if( FAILED(hr) )
	{
		if (geometryPtr)
			geometryPtr->Release();
		GameEngine::GetSingleton()->MessageBox(String("Failed to create path geometry"));
		return false;
	}

	// Write to the path geometry using the geometry sink.
	ID2D1GeometrySink* geometrySinkPtr = nullptr;
	hr = geometryPtr->Open(&geometrySinkPtr);
	if( FAILED(hr) )
	{
		if (geometrySinkPtr)
			geometrySinkPtr->Release();
		geometryPtr->Release();
		GameEngine::GetSingleton()->MessageBox(String("Failed to open path geometry"));
		return false;
	}

	if (SUCCEEDED(hr))
	{
		geometrySinkPtr->BeginFigure(
			D2D1::Point2F((FLOAT) ptsArr[0].x, (FLOAT) ptsArr[0].y),
			D2D1_FIGURE_BEGIN_FILLED
			);

		for (unsigned int i = 0; i<count; ++i)
		{
			geometrySinkPtr->AddLine(D2D1::Point2F((FLOAT) ptsArr[i].x, (FLOAT) ptsArr[i].y));
		}

		geometrySinkPtr->EndFigure(D2D1_FIGURE_END_CLOSED);

		hr = geometrySinkPtr->Close();
	}

	geometrySinkPtr->Release();

	if(SUCCEEDED(hr))
	{
		m_RenderTargetPtr->FillGeometry(geometryPtr, m_ColorBrushPtr);
		geometryPtr->Release();
		return true;
	}

	geometryPtr->Release();
	return false;
}

bool GameEngine::DrawRect(int left, int top, int right, int bottom)
{
	RECT2 rect2(left, top, right, bottom);
	return DrawRect(rect2, 1.0);
}

bool GameEngine::DrawRect(DOUBLE2 topLeft, DOUBLE2 rightbottom, double strokeWidth)
{
	RECT2 rect2(topLeft.x, topLeft.y, rightbottom.x, rightbottom.y);
	return DrawRect(rect2, strokeWidth);
}

bool GameEngine::DrawRect(RECT rect)
{
	RECT2 rect2(rect.left, rect.top, rect.right, rect.bottom);
	return DrawRect(rect2, 1.0);
}

bool GameEngine::DrawRect(RECT2 rect, double strokeWidth)
{
	if (!CanIPaint()) return false;
	if ((rect.right <= rect.left) || (rect.bottom <= rect.top)) MessageBoxA(NULL, "GameEngine::DrawRect error: invalid dimensions!", "GameEngine says NO", MB_OK);
	D2D1_RECT_F d2dRect = D2D1::RectF((FLOAT) rect.left, (FLOAT) rect.top, (FLOAT) rect.right, (FLOAT) rect.bottom);
	m_RenderTargetPtr->DrawRectangle(d2dRect, m_ColorBrushPtr, (FLOAT) strokeWidth);

	return true;
}

bool GameEngine::FillRect(int left, int top, int right, int bottom)
{
	RECT2 rect2(left, top, right, bottom);
	return FillRect(rect2);
}

bool GameEngine::FillRect(DOUBLE2 topLeft, DOUBLE2 rightbottom)
{
	RECT2 rect2(topLeft.x, topLeft.y, rightbottom.x, rightbottom.y);
	return FillRect(rect2);
}

bool GameEngine::FillRect(POINT topLeft, POINT rightbottom)
{
	RECT2 rect2(topLeft.x, topLeft.y, rightbottom.x, rightbottom.y);
	return FillRect(rect2);
}

bool GameEngine::FillRect(RECT rect)
{
	RECT2 rect2(rect.left, rect.top, rect.right, rect.bottom);
	return FillRect(rect2);
}

bool GameEngine::FillRect(RECT2 rect)
{
	if (!CanIPaint()) return false;
	if ((rect.right <= rect.left) || (rect.bottom <= rect.top)) MessageBoxA(NULL, "GameEngine::DrawRect error: invalid dimensions!", "GameEngine says NO", MB_OK);

	D2D1_RECT_F d2dRect = D2D1::RectF((FLOAT) rect.left, (FLOAT) rect.top, (FLOAT) rect.right, (FLOAT) rect.bottom);
	m_RenderTargetPtr->FillRectangle(d2dRect, m_ColorBrushPtr);

	return true;
}

bool GameEngine::DrawRoundedRect(int left, int top, int right, int bottom, int radiusX, int radiusY)
{
	if (!CanIPaint()) return false;
	D2D1_RECT_F d2dRect = D2D1::RectF((FLOAT) left, (FLOAT) top, (FLOAT) (right), (FLOAT) (bottom));
	D2D1_ROUNDED_RECT  d2dRoundedRect = D2D1::RoundedRect(d2dRect, (FLOAT) radiusX, (FLOAT) radiusY);
	m_RenderTargetPtr->DrawRoundedRectangle(d2dRoundedRect, m_ColorBrushPtr, 1.0);
	return true;
}

bool GameEngine::DrawRoundedRect(DOUBLE2 topLeft, DOUBLE2 rightbottom, int radiusX, int radiusY, double strokeWidth)
{
	if (!CanIPaint()) return false;
	D2D1_RECT_F d2dRect = D2D1::RectF((FLOAT) topLeft.x, (FLOAT) topLeft.y, (FLOAT) (rightbottom.x), (FLOAT) (rightbottom.y));
	D2D1_ROUNDED_RECT  d2dRoundedRect = D2D1::RoundedRect(d2dRect, (FLOAT) radiusX, (FLOAT) radiusY);
	m_RenderTargetPtr->DrawRoundedRectangle(d2dRoundedRect, m_ColorBrushPtr,(FLOAT)strokeWidth);
	return true;
}

bool GameEngine::DrawRoundedRect(RECT rect, int radiusX, int radiusY)
{
	if (!CanIPaint()) return false;
	D2D1_RECT_F d2dRect = D2D1::RectF((FLOAT) rect.left, (FLOAT) rect.top, (FLOAT) rect.right, (FLOAT) rect.bottom);
	D2D1_ROUNDED_RECT  d2dRoundedRect = D2D1::RoundedRect(d2dRect, (FLOAT) radiusX, (FLOAT) radiusY);
	m_RenderTargetPtr->DrawRoundedRectangle(d2dRoundedRect, m_ColorBrushPtr, 1.0);
	return true;
}

bool GameEngine::DrawRoundedRect(RECT2 rect, int radiusX, int radiusY, double strokeWidth)
{
	if (!CanIPaint()) return false;
	D2D1_RECT_F d2dRect = D2D1::RectF((FLOAT) rect.left, (FLOAT) rect.top, (FLOAT) rect.right, (FLOAT) rect.bottom);
	D2D1_ROUNDED_RECT  d2dRoundedRect = D2D1::RoundedRect(d2dRect, (FLOAT) radiusX, (FLOAT) radiusY);
	m_RenderTargetPtr->DrawRoundedRectangle(d2dRoundedRect, m_ColorBrushPtr,(FLOAT)strokeWidth);
	return true;
}

bool GameEngine::FillRoundedRect(int left, int top, int right, int bottom, int radiusX, int radiusY)
{
	if (!CanIPaint()) return false;
	D2D1_RECT_F d2dRect = D2D1::RectF((FLOAT) left, (FLOAT) top, (FLOAT) (right), (FLOAT) (bottom));
	D2D1_ROUNDED_RECT  d2dRoundedRect = D2D1::RoundedRect(d2dRect, (FLOAT) radiusX, (FLOAT) radiusY);
	m_RenderTargetPtr->FillRoundedRectangle(d2dRoundedRect, m_ColorBrushPtr);
	return true;
}

bool GameEngine::FillRoundedRect(DOUBLE2 topLeft, DOUBLE2 rightbottom, int radiusX, int radiusY)
{
	if (!CanIPaint()) return false;
	D2D1_RECT_F d2dRect = D2D1::RectF((FLOAT) topLeft.x, (FLOAT) topLeft.y, (FLOAT) (rightbottom.x), (FLOAT) (rightbottom.y));
	D2D1_ROUNDED_RECT  d2dRoundedRect = D2D1::RoundedRect(d2dRect, (FLOAT) radiusX, (FLOAT) radiusY);
	m_RenderTargetPtr->FillRoundedRectangle(d2dRoundedRect, m_ColorBrushPtr);
	return true;
}

bool GameEngine::FillRoundedRect(RECT rect, int radiusX, int radiusY)
{
	if (!CanIPaint()) return false;
	D2D1_RECT_F d2dRect = D2D1::RectF((FLOAT) rect.left, (FLOAT) rect.top, (FLOAT) rect.right, (FLOAT) rect.bottom);
	D2D1_ROUNDED_RECT  d2dRoundedRect = D2D1::RoundedRect(d2dRect, (FLOAT) radiusX, (FLOAT) radiusY);
	m_RenderTargetPtr->FillRoundedRectangle(d2dRoundedRect, m_ColorBrushPtr);
	return true;
}

bool GameEngine::FillRoundedRect(RECT2 rect, int radiusX, int radiusY)
{
	if (!CanIPaint()) return false;
	D2D1_RECT_F d2dRect = D2D1::RectF((FLOAT) rect.left, (FLOAT) rect.top, (FLOAT) rect.right, (FLOAT) rect.bottom);
	D2D1_ROUNDED_RECT  d2dRoundedRect = D2D1::RoundedRect(d2dRect, (FLOAT) radiusX, (FLOAT) radiusY);
	m_RenderTargetPtr->FillRoundedRectangle(d2dRoundedRect, m_ColorBrushPtr);
	return true;
}

bool GameEngine::DrawEllipse(int centerX, int centerY, int radiusX, int radiusY)
{
	if (!CanIPaint()) return false;

	D2D1_ELLIPSE ellipse=D2D1::Ellipse(D2D1::Point2F((FLOAT) centerX, (FLOAT) centerY), (FLOAT) radiusX, (FLOAT) radiusY);
	m_RenderTargetPtr->DrawEllipse(ellipse, m_ColorBrushPtr, 1.0);

	return true;
}

bool GameEngine::DrawEllipse(DOUBLE2 centerPt, double radiusX, double radiusY, double strokeWidth)
{
	if (!CanIPaint()) return false;

	D2D1_ELLIPSE ellipse=D2D1::Ellipse(D2D1::Point2F((FLOAT) centerPt.x, (FLOAT) centerPt.y), (FLOAT) radiusX, (FLOAT) radiusY);
	m_RenderTargetPtr->DrawEllipse(ellipse, m_ColorBrushPtr, (FLOAT) strokeWidth);

	return true;
}

bool GameEngine::FillEllipse(int centerX, int centerY, int radiusX, int radiusY)
{
	if (!CanIPaint()) return false;

	D2D1_ELLIPSE ellipse = D2D1::Ellipse(D2D1::Point2F((FLOAT)centerX, (FLOAT)centerY), (FLOAT)radiusX, (FLOAT)radiusY);
	m_RenderTargetPtr->FillEllipse(ellipse, m_ColorBrushPtr);

	return true;
}

bool GameEngine::FillEllipse(POINT center, int radiusX, int radiusY)
{
	return FillEllipse(center.x, center.y, radiusX, radiusY);
}

bool GameEngine::FillEllipse(DOUBLE2 centerPt, double radiusX, double radiusY)
{
	if (!CanIPaint()) return false;

	D2D1_ELLIPSE ellipse=D2D1::Ellipse(D2D1::Point2F((FLOAT) centerPt.x, (FLOAT) centerPt.y), (FLOAT) radiusX, (FLOAT) radiusY);
	m_RenderTargetPtr->FillEllipse(ellipse, m_ColorBrushPtr);

	return true;
}
bool GameEngine::DrawString(const String& text, RECT boundingRect)
{
	return DrawString(text, boundingRect.left, boundingRect.top, boundingRect.right, boundingRect.bottom);
}

bool GameEngine::DrawString(const String& text, RECT2 boundingRect)
{
	return DrawString(text, (int)boundingRect.left, (int)boundingRect.top, (int)boundingRect.right, (int)boundingRect.bottom);
}

//bool GameEngine::DrawString(string text, RECT boundingRect)
//{
//	return DrawString(text, boundingRect.left, boundingRect.top, boundingRect.right, boundingRect.bottom);
//}
//
//bool GameEngine::DrawString(string text, RECT2 boundingRect)
//{
//	return DrawString(text, (int)boundingRect.left, (int)boundingRect.top, (int)boundingRect.right, (int)boundingRect.bottom);
//}

bool GameEngine::DrawString(const String& text, int left, int top, int right, int bottom)
{
	return DrawString(text, DOUBLE2(left, top), right, bottom); 
}

bool GameEngine::DrawString(const String& text, DOUBLE2 topLeft, double right, double bottom)
{
	tstring stext(text.C_str(), text.C_str() + text.Length());
	if (!CanIPaint()) return false;
	
	D2D1_DRAW_TEXT_OPTIONS options = D2D1_DRAW_TEXT_OPTIONS_CLIP;
	if (right == -1 || bottom == -1) //ignore the right and bottom edge to enable drawing in entire Level
	{
		options = D2D1_DRAW_TEXT_OPTIONS_NONE;
		right = bottom = FLT_MAX;
	}
	D2D1_RECT_F layoutRect = (RectF) ((FLOAT) topLeft.x, (FLOAT) topLeft.y, (FLOAT) (right), (FLOAT) (bottom));
	
	m_RenderTargetPtr->DrawText(stext.c_str(), stext.length(), m_UserFontPtr->GetTextFormat(), layoutRect, m_ColorBrushPtr, options);
	
	return true;
}

//bool GameEngine::DrawString(string text, int left, int top, int right, int bottom)
//{
//	return DrawString(text, DOUBLE2(left, top), right, bottom); 
//}
//
//bool GameEngine::DrawString(string text, DOUBLE2 topLeft, double right, double bottom)
//{
//	if (!CanIPaint()) return false;
//
//	D2D1_SIZE_F dstSize_f = m_RenderTargetPtr->GetSize();
//	D2D1_DRAW_TEXT_OPTIONS options = D2D1_DRAW_TEXT_OPTIONS_CLIP;
//	if (right == -1 || bottom == -1) //ignore the right and bottom edge to enable drawing in entire Level
//	{
//		options = D2D1_DRAW_TEXT_OPTIONS_NONE;
//		right = bottom = FLT_MAX;
//	}
//	D2D1_RECT_F layoutRect = (RectF) ((FLOAT) topLeft.x, (FLOAT) topLeft.y, (FLOAT) (right), (FLOAT) (bottom));
//
//	tstring wText(text.begin(), text.end());
//	m_RenderTargetPtr->DrawText(wText.c_str(), wText.length(), m_UserFontPtr->GetTextFormat(), layoutRect, m_ColorBrushPtr, options);
//
//	return true;
//}

bool GameEngine::DrawBitmap(Bitmap* imagePtr)
{
	if (imagePtr == nullptr) MessageBoxA(NULL, "DrawBitmap called using a bitmap pointer that is a nullptr\nThe MessageBox that will appear after you close this MessageBox is the default error message from visual studio.", "GameEngine says NO", MB_OK);
	RECT2 srcRect2(0, 0, imagePtr->GetWidth(), imagePtr->GetHeight());
	return DrawBitmap(imagePtr, DOUBLE2(0,0), srcRect2);
}

bool GameEngine::DrawBitmap(Bitmap* imagePtr, RECT srcRect)
{
	if (imagePtr == nullptr) MessageBoxA(NULL, "DrawBitmap called using a bitmap pointer that is a nullptr\nThe MessageBox that will appear after you close this MessageBox is the default error message from visual studio.", "GameEngine says NO", MB_OK);
	RECT2 srcRect2(srcRect.left, srcRect.top, srcRect.right, srcRect.bottom);
	return DrawBitmap(imagePtr, DOUBLE2(0,0), srcRect2);
}

bool GameEngine::DrawBitmap(Bitmap* imagePtr, int x, int y)
{
	if (imagePtr == nullptr) MessageBoxA(NULL, "DrawBitmap called using a bitmap pointer that is a nullptr\nThe MessageBox that will appear after you close this MessageBox is the default error message from visual studio.", "GameEngine says NO", MB_OK);
	RECT2 srcRect2(0, 0, imagePtr->GetWidth(), imagePtr->GetHeight());
	return DrawBitmap(imagePtr, DOUBLE2(x,y), srcRect2);
}

bool GameEngine::DrawBitmap(Bitmap* imagePtr, int x, int y, RECT srcRect)
{
	if (imagePtr == nullptr) MessageBoxA(NULL, "DrawBitmap called using a bitmap pointer that is a nullptr\nThe MessageBox that will appear after you close this MessageBox is the default error message from visual studio.", "GameEngine says NO", MB_OK);
	RECT2 srcRect2(srcRect.left, srcRect.top, srcRect.right, srcRect.bottom);
	return DrawBitmap(imagePtr, DOUBLE2(x,y), srcRect2);
}

bool GameEngine::DrawBitmap(Bitmap* imagePtr, DOUBLE2 position)
{
	if (imagePtr == nullptr) MessageBoxA(NULL, "DrawBitmap called using a bitmap pointer that is a nullptr\nThe MessageBox that will appear after you close this MessageBox is the default error message from visual studio.", "GameEngine says NO", MB_OK);
	RECT2 srcRect2(0, 0, imagePtr->GetWidth(), imagePtr->GetHeight());
	return DrawBitmap(imagePtr, position, srcRect2);
}

bool GameEngine::DrawBitmap(Bitmap* imagePtr, DOUBLE2 position, RECT2 srcRect)
{
	if (!CanIPaint()) return false;
	if (imagePtr == nullptr) MessageBoxA(NULL, "DrawBitmap called using a bitmap pointer that is a nullptr\nThe MessageBox that will appear after you close this MessageBox is the default error message from visual studio.", "GameEngine says NO", MB_OK);
	//The size and position, in device-independent pixels in the bitmap's coordinate space, of the area within the bitmap to draw.
	D2D1_RECT_F srcRect_f;
	srcRect_f.left = (FLOAT) srcRect.left;
	srcRect_f.right = (FLOAT) srcRect.right;
	srcRect_f.top = (FLOAT) srcRect.top;
	srcRect_f.bottom = (FLOAT) srcRect.bottom;

	//http://msdn.microsoft.com/en-us/library/dd371880(v=VS.85).aspx
	//The size and position, in device-independent pixels in the render target's coordinate space, 
	//of the area to which the bitmap is drawn. If the rectangle is not well-ordered, nothing is drawn, 
	//but the render target does not enter an error state.
	D2D1_RECT_F dstRect_f;
	dstRect_f.left = (FLOAT) position.x;
	dstRect_f.right = dstRect_f.left + (FLOAT) (srcRect.right - srcRect.left);
	dstRect_f.top = (FLOAT) position.y;
	dstRect_f.bottom =  dstRect_f.top + (FLOAT) (srcRect.bottom - srcRect.top);

	m_RenderTargetPtr->DrawBitmap(imagePtr->GetBitmapPtr(), dstRect_f, (FLOAT) imagePtr->GetOpacity(), m_BitmapInterpolationMode, srcRect_f);

	return true;
}

bool GameEngine::DrawHitRegion(HitRegion* collisionMeshPtr)
{
	if (!CanIPaint()) return false;
	// Set view matrix
	m_RenderTargetPtr->SetTransform(m_MatView.ToMatrix3x2F());
	// Draw the hitregion
	m_RenderTargetPtr->DrawGeometry(collisionMeshPtr->GetTransformedGeometry(), m_ColorBrushPtr);

	//restore the world matrix
	m_RenderTargetPtr->SetTransform((m_MatWorld * m_MatView).ToMatrix3x2F());
	return true;
}

bool GameEngine::FillHitRegion(HitRegion* collisionMeshPtr)
{
	if (!CanIPaint()) return false;
	// Set view matrix
	m_RenderTargetPtr->SetTransform(m_MatView.ToMatrix3x2F());

	// Draw the hitregion
	m_RenderTargetPtr->FillGeometry(collisionMeshPtr->GetTransformedGeometry(), m_ColorBrushPtr);

	//restore the world matrix
	m_RenderTargetPtr->SetTransform((m_MatWorld * m_MatView).ToMatrix3x2F());
	return true;
}

//world matrix operations
void GameEngine::SetWorldMatrix(const MATRIX3X2& mat)
{
	m_MatWorld = mat;
	D2D1::Matrix3x2F matDirect2D = (m_MatWorld * m_MatView).ToMatrix3x2F();
	m_RenderTargetPtr->SetTransform(matDirect2D);
}

MATRIX3X2 GameEngine::GetWorldMatrix()
{
	return m_MatWorld;
}

//view matrix operations
void GameEngine::SetViewMatrix(const MATRIX3X2& mat)
{
	m_MatView = mat;
	D2D1::Matrix3x2F matDirect2D = (m_MatWorld * m_MatView).ToMatrix3x2F();
	m_RenderTargetPtr->SetTransform(matDirect2D);
}

MATRIX3X2 GameEngine::GetViewMatrix()
{
	return m_MatView;
}

void GameEngine::EnableAntiAlias(bool isEnabled)
{
	if(isEnabled)	m_AntialiasMode = D2D1_ANTIALIAS_MODE_PER_PRIMITIVE;
	else			m_AntialiasMode = D2D1_ANTIALIAS_MODE_ALIASED;
	if(m_RenderTargetPtr)m_RenderTargetPtr->SetAntialiasMode(m_AntialiasMode);
}

void GameEngine::SetBitmapInterpolationModeLinear()
{
	m_BitmapInterpolationMode = D2D1_BITMAP_INTERPOLATION_MODE_LINEAR;
}

void GameEngine::SetBitmapInterpolationModeNearestNeighbor()
{
	m_BitmapInterpolationMode = D2D1_BITMAP_INTERPOLATION_MODE_NEAREST_NEIGHBOR;
}

void GameEngine::SetFont(Font* fontPtr)
{
	m_UserFontPtr = fontPtr;
}

Font* GameEngine::GetFont()
{
	return m_UserFontPtr;
}

void GameEngine::SetDefaultFont()
{
	m_UserFontPtr = m_DefaultFontPtr;
}

void GameEngine::RegisterGUI(GUIBase *guiPtr)
{
	m_GUIPtrArr->push_back(guiPtr);
}

void GameEngine::UnRegisterGUI(GUIBase *targetPtr)
{
	vector<GUIBase*>::iterator pos = std::find(m_GUIPtrArr->begin(), m_GUIPtrArr->end(), targetPtr); // find algorithm from STL

	if (pos == m_GUIPtrArr->end()) return;
	else
	{
		m_GUIPtrArr->erase(pos);
		return ;
	}
}

HINSTANCE GameEngine::GetInstance() const
{ 
	return m_hInstance; 
}

HWND GameEngine::GetWindow() const
{ 
	return m_hWindow; 
}

void GameEngine::SetTitleSuffix(const String &suffix)
{
	SetWindowText(m_hWindow, (m_Title + suffix).C_str());
}

String GameEngine::GetTitle() const
{
	return m_Title; 
}

WORD GameEngine::GetIcon() const
{ 
	return m_wIcon; 
}

WORD GameEngine::GetSmallIcon() const
{
	return m_wSmallIcon; 
}

int GameEngine::GetWidth() const
{ 
	return m_iWidth; 
}

int GameEngine::GetHeight() const
{ 
	return m_iHeight; 
}

bool GameEngine::GetSleep() const
{ 
	return m_bSleep?true:false; 
}

ID2D1Factory* GameEngine::GetD2DFactory() const
{ 
	return m_D2DFactoryPtr;
}

IWICImagingFactory* GameEngine::GetWICImagingFactory() const
{ 
	return m_WICFactoryPtr; 
}

ID2D1HwndRenderTarget* GameEngine::GetHwndRenderTarget() const
{ 
	return m_RenderTargetPtr; 
}

IDWriteFactory* GameEngine::GetDWriteFactory() const
{ 
	return m_DWriteFactoryPtr; 
}

POINT GameEngine::GetMousePosition()const
{
	return m_InputPtr->GetMousePosition();
}

void GameEngine::SetIcon(WORD wIcon) 
{ 
	m_wIcon = wIcon; 
}

void GameEngine::SetSmallIcon(WORD wSmallIcon) 
{ 
	m_wSmallIcon = wSmallIcon; 
}

void GameEngine::SetWidth(int iWidth) 
{ 
	m_iWidth = iWidth; 

}

void GameEngine::SetHeight(int iHeight) 
{ 
	m_iHeight = iHeight; 
}

void GameEngine::SetSleep(bool bSleep) 
{ 
	if(m_GameTickTimerPtr == nullptr)
		return;

	m_bSleep = bSleep; 
	if(bSleep)m_GameTickTimerPtr->Stop();
	else m_GameTickTimerPtr->Start();
}

void GameEngine::EnableVSync(bool bEnable)
{
	m_bVSync = bEnable;
}

void GameEngine::GUITick(double deltaTime)
{
	for (GUIBase* guiPtr : *m_GUIPtrArr)
	{
		guiPtr->Tick(deltaTime);
	}
}

void GameEngine::GUIPaint()
{
	for (GUIBase* guiPtr : *m_GUIPtrArr)
	{
		guiPtr->Paint();
	}
}

void GameEngine::GUIConsumeEvents()
{
	for (GUIBase* guiPtr : *m_GUIPtrArr)
	{
		guiPtr->ConsumeEvent();
	}

}

void GameEngine::ApplyGameSettings(GameSettings &gameSettings)
{
	GameEngine::GetSingleton()->SetWidth(gameSettings.GetWindowWidth());
	GameEngine::GetSingleton()->SetHeight(gameSettings.GetWindowHeight());
	GameEngine::GetSingleton()->SetTitle(gameSettings.GetWindowTitle());
	if (gameSettings.IsConsoleEnabled())GameEngine::GetSingleton()->ConsoleCreate();
	GameEngine::GetSingleton()->EnableVSync(gameSettings.IsVSync());
	GameEngine::GetSingleton()->EnableAntiAlias(gameSettings.IsAntiAliasingEnabled());
}

// Input methods
bool GameEngine::IsKeyboardKeyDown(int key) const
{
	return m_InputPtr->IsKeyboardKeyDown(key);
}

bool GameEngine::IsKeyboardKeyPressed(int key) const
{
	return m_InputPtr->IsKeyboardKeyPressed(key);
}

bool GameEngine::IsKeyboardKeyReleased(int key) const
{
	return m_InputPtr->IsKeyboardKeyReleased(key);
}

bool GameEngine::IsMouseButtonDown(int button) const 
{
	return m_InputPtr->IsMouseButtonDown(button);
}

bool GameEngine::IsMouseButtonPressed(int button) const
{
	return m_InputPtr->IsMouseButtonPressed(button);
}

bool GameEngine::IsMouseButtonReleased(int button) const
{
	return m_InputPtr->IsMouseButtonReleased(button);
}

LRESULT GameEngine::HandleEvent(HWND hWindow, UINT msg, WPARAM wParam, LPARAM lParam)
{
	HDC         hDC;
	PAINTSTRUCT ps;

	// Get window rectangle and HDC
	RECT windowClientRect;
	GetClientRect(hWindow, &windowClientRect);

	RECT usedClientRect;
	usedClientRect.left = 0;
	usedClientRect.top = 0;
	usedClientRect.right = GetWidth();
	usedClientRect.bottom = GetHeight();

	// Route Windows messages to game engine member functions
	switch (msg)
	{
	case WM_CREATE:
		// Set the game window 
		SetWindow(hWindow);

		return 0;

	case WM_ACTIVATE:
		// Activate/deactivate the game and update the Sleep status
		if (wParam != WA_INACTIVE)
		{
			//Lock hDC
			hDC = GetDC(hWindow);

			// Release HDC
			ReleaseDC(hWindow, hDC);

			SetSleep(false);
		}
		else
		{			
			//Lock hDC
			hDC = GetDC(hWindow);

			// Release HDC
			ReleaseDC(hWindow, hDC);

			SetSleep(true);
		}
		return 0;

	//when the window is dragged around, stop the timer
	case WM_ENTERSIZEMOVE:
		SetSleep(true);
		return 0;

	case WM_EXITSIZEMOVE:
		SetSleep(false);
		return 0;

	case WM_PAINT:
		//WM_PAINT needs BeginPaint and EndPaint
		hDC = BeginPaint(hWindow, &ps);
		if ( m_bInitialized == true ) ExecuteDirect2DPaint();
		EndPaint(hWindow, &ps);
		return 0;

	//case WM_CTLCOLOREDIT:
	//	return SendMessage((HWND) lParam, WM_CTLCOLOREDIT, wParam, lParam);	// delegate this message to the child window

	//case WM_CTLCOLORBTN:
	//	return SendMessage((HWND) lParam, WM_CTLCOLOREDIT, wParam, lParam);	// delegate this message to the child window

	//case WM_LBUTTONDOWN:
	//	m_GamePtr->MouseButtonAction(true, true, (int) LOWORD(lParam), (int) HIWORD(lParam), wParam);
	//	return 0;

	//case WM_LBUTTONUP:
	//	m_GamePtr->MouseButtonAction(true, false, (int) LOWORD(lParam), (int) HIWORD(lParam), wParam);
	//	return 0;

	//case WM_RBUTTONDOWN:
	//	m_GamePtr->MouseButtonAction(false, true, (int) LOWORD(lParam), (int) HIWORD(lParam), wParam);
	//	return 0;

	//case WM_RBUTTONUP:
	//	m_GamePtr->MouseButtonAction(false, false, (int) LOWORD(lParam), (int) HIWORD(lParam), wParam);
	//	return 0;

	//case WM_MOUSEMOVE:
	//	//Store pos for GetMousePosition()
	//	m_MousePosition.x = (int) LOWORD(lParam);
	//	m_MousePosition.y = (int) HIWORD(lParam);

	//	//Pass the Position to the Game Function
	//	m_GamePtr->MouseMove((int) LOWORD(lParam), (int) HIWORD(lParam), wParam);
	//	return 0;

	case WM_SYSCOMMAND:	// trapping this message prevents a freeze after the ALT key is released
		if (wParam == SC_KEYMENU) return 0;			// see win32 API : WM_KEYDOWN
		else break;    

	case WM_DESTROY:
		// End the game and exit the application
		PostQuitMessage(0);
		return 0;

	case WM_SIZE:
		if(wParam==SIZE_MAXIMIZED)
		{
			// switch off the title bar
			DWORD dwStyle = GetWindowLong(m_hWindow, GWL_STYLE);
			dwStyle &= ~WS_CAPTION;
			SetWindowLong(m_hWindow, GWL_STYLE, dwStyle);
			//If you have changed certain window data using SetWindowLong, you must call SetWindowPos for the changes to take effect.
			SetWindowPos(m_hWindow, 0, 0, 0, 0, 0, SWP_NOSIZE | SWP_NOMOVE | SWP_NOZORDER | SWP_FRAMECHANGED);
			return 0;
		}
		return 0;

	//case WM_KEYUP:
	//	m_GamePtr->KeyPressed((TCHAR)wParam);
	//	return 0;

	case WM_CHAR: //also avaliable: WM_UNICHAR //keydown is a not translated keycode, no shift functionality
		for (GUIBase* guiPtr : *m_GUIPtrArr)
		{
			guiPtr->HandleKeyInput((TCHAR)wParam);
		}
		return 0;
	}

	return DefWindowProc(hWindow, msg, wParam, lParam);
}

#ifdef _DEBUG
InputManager *GameEngine::GetInputManager()
{
	return m_InputPtr;
}
#endif

//------------------------------------------------------------------------------
// GUIBase class definitions. Derived classes visualise a gui control using D2D draw operations
//------------------------------------------------------------------------------
GUIBase::GUIBase() :
	m_FontPtr(nullptr),
	m_bTriggered(false),
	m_bEnabled(true)
{
	Initialize();
}

GUIBase::GUIBase(const String& text) : 
	m_FontPtr(nullptr), 
	m_bTriggered(false),
	m_bEnabled(true)
{
	m_Text = text;
	Initialize();
}

//GUIBase::GUIBase(const string& text) :
//m_FontPtr(nullptr),
//m_bTriggered(false),
//m_bEnabled(true)
//{
//	m_Text = String(text.c_str());
//	Initialize();
//}

void GUIBase::Initialize()
{
	m_DefaultForeColor = COLOR(0, 0, 0);
	m_DefaultBackColor = COLOR(240, 240, 240);
	m_ForeColor = COLOR(0, 0, 0);
	m_BackColor = COLOR(240, 240, 240);
	m_ClientRect = m_BoundingRect = {};
	m_FontPtr = new Font(String("Consolas"), 14);
	m_FontPtr->SetAlignVCenter();
	m_FontPtr->SetAlignHCenter();
	GameEngine::GetSingleton()->RegisterGUI(this);
}

GUIBase::~GUIBase()
{
	GameEngine::GetSingleton()->UnRegisterGUI(this);
	delete m_FontPtr;
}

//---------------------------
// Methods - Member functions
//---------------------------

// Sets a new font for this GUI element. 
// Params: String type: the font typetype
//         int height: the font height in pixels
// Example: myPtr->SetFont("Consolas", 14);
void GUIBase::SetFont(const String& typeRef, int height)
{
	if (this == nullptr) MessageBoxA(NULL, "GUIBase::SetFont() called from a pointer that is a nullptr\nThe MessageBox that will appear after you close this MessageBox is the default error message from visual studio.", "GameEngine says NO", MB_OK);

	delete m_FontPtr;
	m_FontPtr = new Font(typeRef, (float)height);
	m_FontPtr->SetAlignVCenter();
	m_FontPtr->SetAlignHCenter();
	LimitTextLengthToClientArea();
}

void GUIBase::SetText(const String& text)
{
	if (this == nullptr) MessageBoxA(NULL, "GUIBase::SetFont() called from a pointer that is a nullptr\nThe MessageBox that will appear after you close this MessageBox is the default error message from visual studio.", "GameEngine says NO", MB_OK);

	m_Text = text;
	LimitTextLengthToClientArea();
}

String GUIBase::GetText() const
{
	if (this == nullptr) MessageBoxA(NULL, "GUIBase::GetText() called from a pointer that is a nullptr\nThe MessageBox that will appear after you close this MessageBox is the default error message from visual studio.", "GameEngine says NO", MB_OK);

	return m_Text;
}

void GUIBase::SetBounds(int left, int top, int width, int height)
{
	if (this == nullptr) MessageBoxA(NULL, "GUIBase::SetBounds() called from a pointer that is a nullptr\nThe MessageBox that will appear after you close this MessageBox is the default error message from visual studio.", "GameEngine says NO", MB_OK);

	m_BoundingRect = { left, top, left + width, top + height };
	m_ClientRect = m_BoundingRect;
	LimitTextLengthToClientArea();
}

bool GUIBase::PointInRect(RECT r, POINT pt) const
{
	if (pt.x<r.left || pt.x>r.right || pt.y<r.top || pt.y>r.bottom)return false;
	return true;
	//OR
	//if (pt.x>r.left && pt.x<r.right && pt.y>r.top && pt.y<r.bottom)return true;
	//return false;
}

bool GUIBase::PointInRect(RECT r, DOUBLE2 pt) const
{
	if (pt.x<r.left || pt.x>r.right || pt.y<r.top || pt.y>r.bottom)return false;
	return true;
	//OR
	//if (pt.x>r.left && pt.x<r.right && pt.y>r.top && pt.y<r.bottom)return true;
	//return false;
}

void GUIBase::SetEnabled(bool bEnable)
{
	if (this == nullptr) MessageBoxA(NULL, "GUIBase::SetEnabled() called from a pointer that is a nullptr\nThe MessageBox that will appear after you close this MessageBox is the default error message from visual studio.", "GameEngine says NO", MB_OK);

	m_bEnabled = bEnable;
}

void GUIBase::SetBackColor(COLOR backColor)
{
	if (this == nullptr) MessageBoxA(NULL, "GUIBase::SetBackColor() called from a pointer that is a nullptr\nThe MessageBox that will appear after you close this MessageBox is the default error message from visual studio.", "GameEngine says NO", MB_OK);

	m_BackColor = backColor;
}

void GUIBase::SetForeColor(COLOR foreColor)
{
	if (this == nullptr) MessageBoxA(NULL, "GUIBase::SetForeColor() called from a pointer that is a nullptr\nThe MessageBox that will appear after you close this MessageBox is the default error message from visual studio.", "GameEngine says NO", MB_OK);
	m_ForeColor = foreColor;
}

void GUIBase::SetDefaultBackColor()
{
	if (this == nullptr) MessageBoxA(NULL, "GUIBase::SetForeColor() called from a pointer that is a nullptr\nThe MessageBox that will appear after you close this MessageBox is the default error message from visual studio.", "GameEngine says NO", MB_OK);
	m_BackColor = m_DefaultBackColor;
}

void GUIBase::SetDefaultForeColor()
{
	if (this == nullptr) MessageBoxA(NULL, "GUIBase::SetForeColor() called from a pointer that is a nullptr\nThe MessageBox that will appear after you close this MessageBox is the default error message from visual studio.", "GameEngine says NO", MB_OK);
	m_ForeColor = m_DefaultForeColor;
}

void GUIBase::LimitTextLengthToClientArea()
{
	// check that text fits in text box: 1 line and no spaces causing caret to float ouside bounds

	// create a text layout object to retrieve info about the layout
	IDWriteTextLayout *textLayoutPtr = nullptr;
	DWRITE_TEXT_METRICS textMetrix = {};
	bool bRepeat = false;
	do
	{
		GameEngine::GetSingleton()->GetDWriteFactory()->CreateTextLayout(m_Text.C_str(), m_Text.Length(), m_FontPtr->GetTextFormat(),
			(FLOAT)(m_ClientRect.right - m_ClientRect.left),
			(FLOAT)(m_ClientRect.bottom - m_ClientRect.top),
			&textLayoutPtr);

		textLayoutPtr->GetMetrics(&textMetrix);
		textLayoutPtr->Release();
		bRepeat = false;
		if (textMetrix.lineCount > 1 || 
			textMetrix.widthIncludingTrailingWhitespace > (m_ClientRect.right - m_ClientRect.left) /*||
			((textMetrix.widthIncludingTrailingWhitespace > 0) && (textMetrix.height > (m_ClientRect.bottom - m_ClientRect.top)))*/
			)
		{
			// OutputDebugStringA("Text too big for GUI\n");
			// remove last character
			if (m_Text.Length() > 0) m_Text = m_Text.SubStr(0, m_Text.Length() - 1);
			bRepeat = true;
		}
	} while (bRepeat);
}

//-----------------------------------------------------------------
// TextBox methods
//-----------------------------------------------------------------
TextBox::TextBox() :
	GUIBase(),
	m_bArmed(false),
	m_BlinkFrequency(2),
	m_AccumulatedTime(0),
	m_bCaretBlinkState(true)
{
	m_DefaultBackColor = m_BackColor = COLOR(240, 240, 240);
}

TextBox::TextBox(const String& text) :
	GUIBase(text),
	m_bArmed(false),
	m_BlinkFrequency(2),
	m_AccumulatedTime(0),
	m_bCaretBlinkState(true)
{
	m_DefaultBackColor = m_BackColor = COLOR(240, 240, 240);
}

//TextBox::TextBox(const string& text) :
//	GUIBase(text),
//	m_bArmed(false),
//	m_BlinkFrequency(2),
//	m_AccumulatedTime(0),
//	m_bCaretBlinkState(true)
//{
//	m_DefaultBackColor = m_BackColor = COLOR(240, 240, 240);
//}

TextBox::~TextBox()
{
}

//---------------------------
// Methods - Member functions
//---------------------------

//overriding inherited
void TextBox::SetBounds(int left, int top, int width, int height)
{
	if (this == nullptr) MessageBoxA(NULL, "TextBox::SetBounds() called from a pointer that is a nullptr\nThe MessageBox that will appear after you close this MessageBox is the default error message from visual studio.", "GameEngine says NO", MB_OK);

	m_BoundingRect = { left, top, left + width, top + height };
	m_ClientRect = { left + m_ClientInset, top + m_ClientInset, left + width - m_ClientInset * 2, top + height - m_ClientInset * 2 };
	LimitTextLengthToClientArea();
}

void TextBox::Tick(double deltaTime)
{
	if (!m_bEnabled)
	{
		m_bArmed = false;
		return;
	}

	//RMB in button rect armes the button and paint will draw the pressed button
	if (GameEngine::GetSingleton()->IsMouseButtonDown(VK_LBUTTON))
	{
		MATRIX3X2 matInverse = (GameEngine::GetSingleton()->GetWorldMatrix() * GameEngine::GetSingleton()->GetViewMatrix()).Inverse();

		DOUBLE2 mouseScreenSpace(GameEngine::GetSingleton()->GetMousePosition().x, GameEngine::GetSingleton()->GetMousePosition().y);
		DOUBLE2 mouseViewSpace = matInverse.TransformPoint(mouseScreenSpace);
		if (PointInRect(m_BoundingRect, mouseViewSpace))
		{
			m_bArmed = true;
		}
		else m_bArmed = false;
	}

	// for blinking caret
	m_AccumulatedTime += deltaTime;
	if (m_AccumulatedTime > (1 / m_BlinkFrequency))
	{
		m_AccumulatedTime = 0;
		m_bCaretBlinkState = !m_bCaretBlinkState;
	}
}

void TextBox::Paint()
{
	if (m_BoundingRect.bottom - m_BoundingRect.top <= 0 ||
		m_BoundingRect.right - m_BoundingRect.left <= 0)
	{
		MessageBoxA(NULL, "Impossible to draw the TextBox, it has no valid bounds!", "GameEngine says NO", MB_OK);
		exit(-1);
	}

	//Store font
	Font *originalFont = GameEngine::GetSingleton()->GetFont();
	// make sure that the text is left aligned
	m_FontPtr->SetAlignHLeft();
	// working copy of the bounds
	RECT r = m_BoundingRect;

	//border color depends on armed state: filling is faster than line drawing
	if (!m_bArmed)
	{
		GameEngine::GetSingleton()->SetColor(COLOR(201, 201, 201));
		GameEngine::GetSingleton()->FillRect(r.left, r.top, r.right, r.bottom);
	}
	else
	{
		GameEngine::GetSingleton()->SetColor(COLOR(101, 101, 101));
		GameEngine::GetSingleton()->FillRect(r.left, r.top, r.right, r.bottom);
	}

	// fill interior
	++r.left; ++r.top; --r.right; --r.bottom;
	GameEngine::GetSingleton()->SetColor(m_BackColor);
	GameEngine::GetSingleton()->FillRect(r.left, r.top, r.right, r.bottom);

	GameEngine::GetSingleton()->SetFont(m_FontPtr);

	// Draw forecolor when this is enabled
	if(m_bEnabled)GameEngine::GetSingleton()->SetColor(m_ForeColor);
	
	// GRAY when disabled
	else GameEngine::GetSingleton()->SetColor(COLOR(127,127,127));
	
	// Draw the text
	GameEngine::GetSingleton()->DrawString(m_Text, m_BoundingRect.left + 2, m_BoundingRect.top + 2, m_BoundingRect.right - 2, m_BoundingRect.bottom - 2);

	// draw caret
	if (m_bArmed) DrawCaret();

	//restore font
	GameEngine::GetSingleton()->SetFont(originalFont);
}

void TextBox::DrawCaret()
{
	// only if blinking state is "on"
	if (m_bCaretBlinkState)
	{
		// create a text layout object to retrieve info about the layout
		IDWriteTextLayout *textLayoutPtr;
		GameEngine::GetSingleton()->GetDWriteFactory()->CreateTextLayout(m_Text.C_str(), m_Text.Length(), m_FontPtr->GetTextFormat(),
			(FLOAT)(m_BoundingRect.right - m_BoundingRect.left),
			(FLOAT)(m_BoundingRect.bottom - m_BoundingRect.top),
			&textLayoutPtr);

		// use the text layout object to retrieve info about the caret coordinates
		DWRITE_HIT_TEST_METRICS hitTestMetrics = {};
		FLOAT caretX = 0, caretY = 0;
		textLayoutPtr->HitTestTextPosition(m_Text.Length() - 1, true, &caretX, &caretY, &hitTestMetrics);

		// draw the caret
		GameEngine::GetSingleton()->DrawLine(
			DOUBLE2(m_BoundingRect.left + 2 + caretX, m_BoundingRect.top + caretY),
			DOUBLE2(m_BoundingRect.left + 2 + caretX, m_BoundingRect.top + caretY + hitTestMetrics.height)
			);
		textLayoutPtr->Release();
	}
}

void TextBox::HandleKeyInput(TCHAR c)
{
	if (m_bArmed)
	{
		switch (c)
		{
		case VK_BACK:
			if (m_Text.Length() > 0) m_Text = m_Text.SubStr(0, m_Text.Length() - 1);
			break;
		case VK_RETURN:
			m_bTriggered = true;
			break;
		default:
			m_Text += String(c);
		}
		LimitTextLengthToClientArea();
	}
}

bool TextBox::IsEntered() const
{
	if (this == nullptr) MessageBoxA(NULL, "TextBox::IsEntered() called from a pointer that is a nullptr\nThe MessageBox that will appear after you close this MessageBox is the default error message from visual studio.", "GameEngine says NO", MB_OK);
	return m_bTriggered;
}

void TextBox::ConsumeEvent()
{
	m_bTriggered = false;
}

//-----------------------------------------------------------------
// Button methods
//-----------------------------------------------------------------
Button::Button() :
	GUIBase(),
	m_bArmed(false),
	m_BmpReleasedPtr(nullptr),
	m_BmpPressedPtr(nullptr),
	m_bImageMode(false)
{
	m_DefaultBackColor = m_BackColor = COLOR(227, 227, 227);
}

Button::Button(const String& text) :
	GUIBase(text),
	m_bArmed(false),
	m_BmpReleasedPtr(nullptr),
	m_BmpPressedPtr(nullptr),
	m_bImageMode(false)
{
	m_DefaultBackColor = m_BackColor = COLOR(227, 227, 227);
}

//Button::Button(const string& text) :
//	GUIBase(text),
//	m_bArmed(false),
//	m_BmpReleasedPtr(nullptr),
//	m_BmpPressedPtr(nullptr),
//	m_bImageMode(false)
//{
//	m_DefaultBackColor = m_BackColor = COLOR(227, 227, 227);
//}


Button::~Button()
{
	delete m_BmpPressedPtr;
	delete m_BmpReleasedPtr;
}

//---------------------------
// Methods - Member functions
//---------------------------
void Button::Paint()
{
	if (m_BoundingRect.bottom - m_BoundingRect.top <= 0 ||
		m_BoundingRect.right - m_BoundingRect.left <= 0)
	{
			MessageBoxA(NULL, "Impossible to draw the Button, it has no valid bounds!", "GameEngine says NO", MB_OK);
			exit(-1);
	}
	// store original font
	Font *originalFont = GameEngine::GetSingleton()->GetFont();

	if (!m_bImageMode) DrawClassicButton();
	else DrawImageButton();

	//restore font
	GameEngine::GetSingleton()->SetFont(originalFont);
}

void Button::DrawClassicButton()
{
	// Draw the borders
	RECT r = m_BoundingRect;
	GameEngine::GetSingleton()->SetColor(COLOR(101, 101, 101));
	GameEngine::GetSingleton()->FillRect(r.left, r.top, r.right, r.bottom);

	++r.left; ++r.top; --r.right; --r.bottom;
	if (!m_bArmed) GameEngine::GetSingleton()->SetColor(COLOR(254, 254, 254));
	else GameEngine::GetSingleton()->SetColor(COLOR(101, 101, 101));
	GameEngine::GetSingleton()->FillRect(r.left, r.top, r.right, r.bottom);

	// Fill interior
	++r.left; ++r.top; --r.right; --r.bottom;
	GameEngine::GetSingleton()->SetColor(m_BackColor);
	GameEngine::GetSingleton()->FillRect(r.left, r.top, r.right, r.bottom);

	// Set the Font
	GameEngine::GetSingleton()->SetFont(m_FontPtr);

	if (!m_bArmed)
	{

		GameEngine::GetSingleton()->SetColor(COLOR(101, 101, 101));
		GameEngine::GetSingleton()->DrawLine(m_BoundingRect.right - 1, m_BoundingRect.top + 1, m_BoundingRect.right - 1, m_BoundingRect.bottom - 1);
		GameEngine::GetSingleton()->DrawLine(m_BoundingRect.left + 1, m_BoundingRect.bottom - 1, m_BoundingRect.right - 1, m_BoundingRect.bottom - 1);

		GameEngine::GetSingleton()->SetColor(COLOR(160, 160, 160));
		GameEngine::GetSingleton()->DrawLine(m_BoundingRect.right - 2, m_BoundingRect.top + 2, m_BoundingRect.right - 2, m_BoundingRect.bottom - 2);
		GameEngine::GetSingleton()->DrawLine(m_BoundingRect.left + 2, m_BoundingRect.bottom - 2, m_BoundingRect.right - 2, m_BoundingRect.bottom - 2);

		// Draw fore color when this is enabled
		if (m_bEnabled)GameEngine::GetSingleton()->SetColor(m_ForeColor);

		// gray when disabled
		else GameEngine::GetSingleton()->SetColor(COLOR(187, 187, 187));

		GameEngine::GetSingleton()->DrawString(m_Text, m_BoundingRect);
	}
	else
	{
		GameEngine::GetSingleton()->SetColor(COLOR(101, 101, 101));
		GameEngine::GetSingleton()->DrawLine(m_BoundingRect.left + 2, m_BoundingRect.top + 2, m_BoundingRect.right - 2, m_BoundingRect.top + 2);
		GameEngine::GetSingleton()->DrawLine(m_BoundingRect.left + 2, m_BoundingRect.top + 2, m_BoundingRect.left + 2, m_BoundingRect.bottom - 2);

		GameEngine::GetSingleton()->SetColor(COLOR(160, 160, 160));
		GameEngine::GetSingleton()->DrawLine(m_BoundingRect.left + 2, m_BoundingRect.top + 3, m_BoundingRect.right - 3, m_BoundingRect.top + 3);
		GameEngine::GetSingleton()->DrawLine(m_BoundingRect.left + 3, m_BoundingRect.top + 3, m_BoundingRect.left + 3, m_BoundingRect.bottom - 3);

		//++r.left; ++r.top; --r.right; --r.bottom;
		//if (!m_bArmed) GameEngine::GetSingleton()->SetColor(COLOR(240, 240, 240));
		//else GameEngine::GetSingleton()->SetColor(COLOR(180, 180, 180));
		////GameEngine::GetSingleton()->SetColor(COLOR(240, 240, 240));
		//GameEngine::GetSingleton()->FillRect(r.left, r.top, r.right, r.bottom);
		GameEngine::GetSingleton()->SetColor(m_ForeColor);
		GameEngine::GetSingleton()->DrawString(m_Text, m_BoundingRect.left + 2, m_BoundingRect.top + 2, m_BoundingRect.right + 2, m_BoundingRect.bottom + 2);
	}
}

void Button::DrawImageButton()
{
	if (m_bArmed)
	{
		GameEngine::GetSingleton()->DrawBitmap(m_BmpPressedPtr, m_BoundingRect.left, m_BoundingRect.top);
	}
	else
	{
		GameEngine::GetSingleton()->DrawBitmap(m_BmpReleasedPtr, m_BoundingRect.left, m_BoundingRect.top);
	}
}

void Button::Tick(double deltaTime)
{
	if (!m_bEnabled)
	{
		m_bArmed = false;
		return;
	}

	MATRIX3X2 matInverse = (GameEngine::GetSingleton()->GetWorldMatrix() * GameEngine::GetSingleton()->GetViewMatrix()).Inverse();

	DOUBLE2 mouseScreenSpace(GameEngine::GetSingleton()->GetMousePosition().x, GameEngine::GetSingleton()->GetMousePosition().y);
	DOUBLE2 mouseViewSpace = matInverse.TransformPoint(mouseScreenSpace);

	//RMB in button rect armes the button and paint will draw the pressed button
	if (PointInRect(m_BoundingRect, mouseViewSpace) && GameEngine::GetSingleton()->IsMouseButtonDown(VK_LBUTTON))
	{
		m_bArmed = true;
	}
	else
	{
		//if mouse button is released while in rect, then pressed is true
		if (m_bArmed && !GameEngine::GetSingleton()->IsMouseButtonDown(VK_LBUTTON) && PointInRect(m_BoundingRect, mouseViewSpace))
		{
			m_bTriggered = true;
			m_bArmed = false;
		}
		//while armed the RMB is released or outside the rect, then armed is false
		else if (m_bArmed && (!GameEngine::GetSingleton()->IsMouseButtonDown(VK_LBUTTON) || !PointInRect(m_BoundingRect, mouseViewSpace)))
		{
			m_bArmed = false;
		}
	}
}

bool Button::IsPressed() const
{
	if (this == nullptr) MessageBoxA(NULL, "TextBox::IsPressed() called from a pointer that is a nullptr\nThe MessageBox that will appear after you close this MessageBox is the default error message from visual studio.", "GameEngine says NO", MB_OK);

	return m_bTriggered;
}

void Button::ConsumeEvent()
{
	m_bTriggered = false;
}

void Button::SetPressedBitmap(const String& filenameRef)
{
	m_BmpPressedPtr = new Bitmap(filenameRef);
}

void Button::SetPressedBitmap(HINSTANCE hInstance, unsigned resId)
{
	m_BmpPressedPtr = new Bitmap(hInstance, resId);
}

void Button::SetReleasedBitmap(const String& filenameRef)
{
	m_BmpReleasedPtr = new Bitmap(filenameRef);
}

void Button::SetReleasedBitmap(HINSTANCE hInstance, unsigned resId)
{
	m_BmpReleasedPtr = new Bitmap(hInstance, resId);
}

void Button::SetImageMode(bool bImageMode)
{
	m_bImageMode = bImageMode;
}

//-----------------------------------------------------------------
// global String operator overloads
//-----------------------------------------------------------------
#ifdef _DEBUG
#include <set>
unsigned String_debug_counter;
std::set<String *> String_debug_all;

static inline void PUSHSTRING(String *s)
{
	String_debug_all.insert(s);
}

static inline void POPSTRING(String *s)
{
	auto pos = std::find(String_debug_all.begin(), String_debug_all.end(), s);
	if (pos != String_debug_all.end())
		String_debug_all.erase(pos);
	else
		assert(0);
}

unsigned String::GetCounter()
{
	return String_debug_counter;
}

void String::SetCounter(unsigned counter)
{
	String_debug_counter = counter;
}

#define INC_STRINGREF do {if (m_TextPtr) String_debug_counter++;} while(0)
#define DEC_STRINGREF do {if (m_TextPtr) String_debug_counter--;} while(0)
#else
#define INC_STRINGREF
#define DEC_STRINGREF
#define PUSHSTRING(X)
#define POPSTRING(X)
#endif

static inline void nop_function() {}

void String::Allocate(unsigned nb)
{
	if (m_TextPtr)
	{
		DEC_STRINGREF;
		delete[] m_TextPtr;
	}
	{
		m_TextPtr = new TCHAR[nb];
		m_Length = nb;
		INC_STRINGREF;
	}
}

String& operator+=(String& lhs, const wchar_t* wideTextPtr)
{
	return lhs += String(wideTextPtr);
}

String& operator+=(String& lhs, const char* singleTextPtr)
{
	return lhs += String(singleTextPtr);
}

String operator+(String & lhs, const wchar_t* wideTextPtr)
{
	return lhs + String(wideTextPtr);
}

String operator+(String & lhs, char* singleTextPtr)
{
	return lhs + String(singleTextPtr);
}

//-----------------------------------------------------------------
// String methods
//-----------------------------------------------------------------

String::String(String const &sRef) : m_TextPtr(nullptr), m_Length(0)
{
	PUSHSTRING(this);
	Allocate(sRef.m_Length);

	auto err = _tcsncpy_s(m_TextPtr, m_Length, sRef.m_TextPtr, sRef.m_Length);
	if (err)
	{
		TCHAR buffer[256];
		_wcserror_s(buffer, err);
		exit(1);
	}
}

String::String(String &&mRef) : m_TextPtr(nullptr), m_Length(0)
{
	PUSHSTRING(this);
	m_TextPtr = mRef.m_TextPtr;
	m_Length = mRef.m_Length;
	mRef.m_TextPtr = nullptr;
	mRef.m_Length = -1;
	mRef.Allocate(1);
}

String::String(const wchar_t* wideTextPtr) : m_TextPtr(nullptr), m_Length(0)
{
	PUSHSTRING(this);
#ifdef UNICODE
	Allocate(wcslen(wideTextPtr) + 1); // include room for null terminator

	errno_t err = wcscpy_s(m_TextPtr, m_Length, wideTextPtr);
	if (err)
	{
		TCHAR buffer[256];
		_wcserror_s(buffer, err);
		exit(1);
	}
#else
#error "MULTIBYTE NOT IMPLEMENTED!"
	//FIXME!
	m_TextPtr = new TCHAR[2 * wcslen(wideTextPtr) + 1];
	m_Length = wcstombs(reinterpret_cast<char *>(m_TextPtr), reinterpret_cast<const wchar_t *>(wideTextPtr), 2 * m_Length);//WideCharToMultiByte(CP_ACP, 0, wideTextPtr, -1, (char*)m_TextPtr, m_Length, NULL, NULL) + 1;
	m_TextPtr[m_Length - 1] = '\0';
#endif
}

String::String(char const* singleTextPtr) : m_TextPtr(nullptr), m_Length(0)
{
	PUSHSTRING(this);
	unsigned inLength = strlen(singleTextPtr);
	Allocate(inLength + 1); // include room for null terminator

#ifdef UNICODE
	size_t nb;
	errno_t err = mbstowcs_s(&nb, m_TextPtr, m_Length, singleTextPtr, inLength);
	if (err)
	{
		TCHAR buffer[256];
		_wcserror_s(buffer, err);
		exit(1);
	}
	m_TextPtr[nb - 1] = '\0';
	assert(nb == m_Length);
#else
#error "MULTIBYTE NOT IMPLEMENTED!"
	strncpy(m_TextPtr, singleTextPtr, m_Length);
#endif
}

String::String(wchar_t character) : m_TextPtr(nullptr), m_Length(0)
{
	PUSHSTRING(this);
	tstringstream ss;
	ss << character;
	*this = String(ss.str().c_str());
	return;

#ifdef UNICODE
	Allocate(2); // include room for null terminator

	m_TextPtr[0] = character;
	m_TextPtr[1] = '\0';
#else
#error "MULTIBYTE NOT IMPLEMENTED!"
	m_TextPtr *tmp = new char[MB_CUR_MAX + 1];
	m_Length = wctomb(tmp, character) + 1;
	m_TextPtr[m_Length - 1] = '\0';
#endif
}

String::String(char character) : m_TextPtr(nullptr), m_Length(0)
{
	PUSHSTRING(this);
	tstringstream ss;
	ss << character;
	*this = String(ss.str().c_str());
	return;

	Allocate(2); // include room for null terminator

	m_TextPtr[0] = TCHAR(character);
	m_TextPtr[1] = '\0';
}

String::String(int number) : m_TextPtr(nullptr), m_Length(0)
{
	PUSHSTRING(this);
	tstringstream buffer;
	buffer << int(number);
	*this = String(buffer.str().c_str());
}

String::String(unsigned int number) : m_TextPtr(nullptr), m_Length(0)
{
	PUSHSTRING(this);
	tstringstream buffer;
	buffer << unsigned(number);
	*this = String(buffer.str().c_str());
}

String::String(double number, int precision) : m_TextPtr(nullptr), m_Length(0)
{
	PUSHSTRING(this);
	// http://www.cplusplus.com/reference/ios/ios_base/precision/

	tstringstream buffer;
	if (precision > -1) buffer << std::fixed << std::setprecision(precision) << number;
	*this = String(buffer.str().c_str());
}

String::~String()
{
	POPSTRING(this);
	DEC_STRINGREF;
	delete[] m_TextPtr;
}

String& String::operator=(String const& sRef)
{
	if (this != &sRef) // beware of self assignment: s = s
	{
		Allocate(sRef.m_Length);
		errno_t err = _tcsncpy_s(m_TextPtr, m_Length, sRef.m_TextPtr, sRef.m_Length);
		if (err)
		{
			TCHAR buffer[256];
			_wcserror_s(buffer, err);
			exit(1);
		}
	}
	return *this;
}

String& String::operator=(String &&mRef)
{
	auto tmpBuf = this->m_TextPtr;
	auto tmpLen = this->m_Length;

	this->m_TextPtr = mRef.m_TextPtr;
	this->m_Length = mRef.m_Length;

	mRef.m_TextPtr = tmpBuf;
	mRef.m_Length = tmpLen;

	return *this;
}

String& String::operator+=(String const& sRef)
{
	return *this = *this + sRef;
}

String String::operator+(String const& sRef) const
{
	tstringstream ss;
	ss << this->m_TextPtr << sRef.m_TextPtr;
	return String(ss.str().c_str());
}

String String::operator+(char const* sRef) const
{
	tstringstream ss;
	ss << this->m_TextPtr << String{sRef}.m_TextPtr;
	return String(ss.str().c_str());
}

bool String::operator==(String const& sRef) const
{
	return this->Compare(sRef);
}

TCHAR String::At(unsigned index) const
{
	if (index > this->Length() - 1) return 0;

	return m_TextPtr[index];
}

String String::SubStr(unsigned index) const
{
	if (index > this->Length() - 1) return String();

	return String(m_TextPtr + index);
}

String String::SubStr(unsigned index, unsigned length) const
{
	if (index + length - 1 > this->Length() - 1) return String();

	String newString = *this;
	newString.m_TextPtr[index + length] = TEXT('\0');

	return String(newString.m_TextPtr + index);
}

int String::Find(TCHAR character) const
{
	for (unsigned index = 0; index < m_Length - 1; ++index)
		if (m_TextPtr[index] == character)
			return index;
	return -1;
}

int String::Rfind(TCHAR character) const
{
	// start on pos, one before the \0
	for (unsigned index = 0; index < m_Length - 1; ++index)
		if (m_TextPtr[m_Length - 1 - index] == character)
			return index;
	return -1;
}

int String::Find(const String &sRef) const
{
	// return false if 2nd string is longer than 1st string 
	if (this->Length() < sRef.Length()) return -1;

	//empty string(s)
	if (sRef.Length() < 1 || this->Length() < 1) return -1;

	for (unsigned index = 0; index <= (this->Length() - sRef.Length()); ++index) {
		String temp = this->SubStr(index, sRef.Length());
		if (temp.Compare(sRef))
			return index;
	}

	return -1;

}

int String::Rfind(const String& sRef) const
{
	// return false if 2nd string is longer than 1st string 
	if (this->Length() < sRef.Length()) return -1;

	//empty string(s)
	if (sRef.Length() < 1 || this->Length() < 1) return -1;


	for (int index = this->Length() - sRef.Length(); index >= 0; --index) {
		String temp = this->SubStr(index, sRef.Length());
		if (temp.Compare(sRef))
			return index;
	}

	return -1;
}

unsigned String::Length() const
{
	return m_Length - 1; // don't include the null terminator when asked how many characters are in the string
}

bool String::Compare(String const& sRef) const
{
	if (sRef.Length() != this->Length()) return false;

	return _tcscmp(this->C_str(), sRef.C_str()) ? false : true; // return true if cmp returns 0, false if not
}

int String::ToInteger() const
{
	return _tstoi(this->C_str());
}

double String::ToDouble() const
{
	return _tcstod(this->C_str(), 0);
}

String String::ToLower() const
{
	String res = *this;
	for (unsigned i = 0; i < m_Length - 1; ++i)
		res.m_TextPtr[i] = tolower(m_TextPtr[i]);
	return res;
}

TCHAR* String::C_str() const
{
	return m_TextPtr;
}

POINT String::DrawSize(Font *fnt)
{
	fnt = fnt ? fnt : GameEngine::GetSingleton()->GetFont();
	IDWriteTextLayout *textLayoutPtr = nullptr;
	DWRITE_TEXT_METRICS textMetrix = {};
	auto factory = GameEngine::GetSingleton()->GetDWriteFactory();
	factory->CreateTextLayout(m_TextPtr, m_Length - 1, fnt->GetTextFormat(), FLT_MAX, FLT_MAX, &textLayoutPtr);
	textLayoutPtr->GetMetrics(&textMetrix);
	textLayoutPtr->Release();
	return POINT{ static_cast<LONG>(textMetrix.width + (1 - FLT_EPSILON)), static_cast<LONG>(textMetrix.height + (1 - FLT_EPSILON)) };
}

void String::Trim()
{
	unsigned start = 0, end = m_Length - 2;
	for (; start < end; start++)
		if (!isspace(m_TextPtr[start]))
			break;

	for (; start < end; end--)
		if (!isspace(m_TextPtr[end]))
			break;

	assert(end + 1 >= 0);
	assert(end + 1 < m_Length);
	assert(start >= 0);
	assert(start < m_Length);

	m_TextPtr[end + 1] = 0;
	*this = String(m_TextPtr + start);
}

//-----------------------------------------------------------------
// OutputDebugString functions
//-----------------------------------------------------------------
void OutputDebugString(const String& text)
{
	OutputDebugString(text.C_str());
}

// Create resources which are not bound
// to any device. Their lifetime effectively extends for the
// duration of the app. These resources include the Direct2D and
// DirectWrite factories,  and a DirectWrite Text Format object
// (used for identifying particular font characteristics).
//
void GameEngine::CreateDeviceIndependentResources()
{
	CreateD2DFactory();
	CreateWICFactory();
	CreateWriteFactory();
}

void GameEngine::CreateD2DFactory()
{
	HRESULT hr;
	// Create a Direct2D factory.
	ID2D1Factory* localD2DFactoryPtr = nullptr;
	if(!m_D2DFactoryPtr)
	{
		hr = D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED, &localD2DFactoryPtr);
		if(FAILED(hr))
		{
			MessageBox(String("Create D2D Factory Failed"));
			exit(-1);
		}
		m_D2DFactoryPtr = localD2DFactoryPtr;
	}
}

void GameEngine::CreateWICFactory()
{
	HRESULT hr;
	// Create a WIC factory if it does not exists
	IWICImagingFactory* localWICFactoryPtr = nullptr;
	if(!m_WICFactoryPtr)
	{
		hr = CoCreateInstance(CLSID_WICImagingFactory, NULL, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&localWICFactoryPtr));
		if(FAILED(hr))
		{
			MessageBox(String("Create WIC Factory Failed"));
			exit(-1);
		}
		m_WICFactoryPtr = localWICFactoryPtr;
	}
}

void GameEngine::CreateWriteFactory()
{
	HRESULT hr;
	// Create a DirectWrite factory.
	IDWriteFactory* localDWriteFactoryPtr = nullptr;
	if(!m_DWriteFactoryPtr)
	{
		hr = DWriteCreateFactory(DWRITE_FACTORY_TYPE_SHARED, __uuidof(localDWriteFactoryPtr), reinterpret_cast<IUnknown **>(&localDWriteFactoryPtr));
		if(FAILED(hr))
		{
			MessageBox(String("Create WRITE Factory Failed"));
			exit(-1);
		}
		m_DWriteFactoryPtr = localDWriteFactoryPtr;
	}
}

//
//  This method creates resources which are bound to a particular
//  Direct3D device. It's all centralized here, in case the resources
//  need to be recreated in case of Direct3D device loss (eg. display
//  change, remoting, removal of video card, etc).
//
void GameEngine::CreateDeviceResources()
{
	HRESULT hr = S_OK;

	if (!m_RenderTargetPtr)
	{
		D2D1_SIZE_U size = D2D1::SizeU((UINT) GetWidth(), (UINT) GetHeight());

		// Create a Direct2D render target.
		// EndPaint waits till VBLank !!! when OPTIONS_NONE
		//use D2D1_PRESENT_OPTIONS::D2D1_PRESENT_OPTIONS_NONE for vblank sync
		//and D2D1_PRESENT_OPTIONS::D2D1_PRESENT_OPTIONS_IMMEDIATELY for no waiting
		//D2D1_PRESENT_OPTIONS_RETAIN_CONTENTS   
		D2D1_PRESENT_OPTIONS pres_opt;
		//if(m_GameConfiguratorPtr->GetWaitForDisplayRefresh())pres_opt = D2D1_PRESENT_OPTIONS_NONE;
		//else 
		if(m_bVSync)
		{
			//wait for vertical blanking
			pres_opt = D2D1_PRESENT_OPTIONS_NONE;
		}
		else
		{
			//do NOT wait for vertical blanking
			pres_opt = D2D1_PRESENT_OPTIONS_IMMEDIATELY;
		}
		//Peter: DPI setting van Display kan verschillen, waardoor client area niet correct afmetingen heeft
		D2D1_RENDER_TARGET_PROPERTIES rtp = D2D1::RenderTargetProperties();
		rtp.dpiX = 96;
		rtp.dpiY = 96;
		hr = m_D2DFactoryPtr->CreateHwndRenderTarget(rtp, D2D1::HwndRenderTargetProperties(m_hWindow, size, pres_opt), &m_RenderTargetPtr);
		
		if(FAILED(hr))
		{
			MessageBox(String("Create CreateDeviceResources Failed"));
			exit(-1);
		}

		//set alias mode
		m_RenderTargetPtr->SetAntialiasMode(m_AntialiasMode);

		// Create a brush.
		m_RenderTargetPtr->CreateSolidColorBrush((D2D1::ColorF) D2D1::ColorF::Black, &m_ColorBrushPtr);

		//Create a Font

		m_UserFontPtr = m_DefaultFontPtr;
		m_bInitialized = true;
	}
}

//
//  Discard device-specific resources which need to be recreated
//  when a Direct3D device is lost
//
void GameEngine::DiscardDeviceResources()
{
	m_bInitialized = false;
	if (m_ColorBrushPtr) 
	{
		m_ColorBrushPtr->Release();
		m_ColorBrushPtr = nullptr;
	}
	if (m_RenderTargetPtr) 
	{
		m_RenderTargetPtr->Release();
		m_RenderTargetPtr = nullptr;
	}
}

void GameEngine::D2DBeginPaint()
{
	if(m_RenderTargetPtr)
	{
		m_RenderTargetPtr->BeginDraw();
		m_RenderTargetPtr->SetTransform(D2D1::Matrix3x2F::Identity());
		m_RenderTargetPtr->Clear((D2D1::ColorF) D2D1::ColorF::White);
		// set black as intial color for every frame draw
		m_ColorBrushPtr->SetColor(D2D1::ColorF((FLOAT)(0.0), (FLOAT)(0.0), (FLOAT)(0.0), (FLOAT)(1.0)));
	}
}

bool GameEngine::D2DEndPaint()
{
	HRESULT hr=S_OK;
	hr = m_RenderTargetPtr->EndDraw();

	if (hr == D2DERR_RECREATE_TARGET)
	{
		MessageBox(String(" Direct2D error: RenderTarget lost.\nThe gameEngine terminates the game.\n"));
		//DiscardDeviceResources();
		return false; //app should close or re-initialize
	}
	return true;
}

//=======================================================================================
// StopWatch.cpp by Frank Luna (C) 2008 All Rights Reserved.
// Adapted for DAE GP1 by Bart Uyttenhove
//=======================================================================================
StopWatch::StopWatch() : m_SecondsPerCount(0.0), m_DeltaTime(-1.0), m_BaseTime(0), m_PausedTime(0), m_PrevTime(0), m_CurrTime(0), m_bStopped(false)
{
	__int64 countsPerSec;
	QueryPerformanceFrequency((LARGE_INTEGER*) &countsPerSec);
	m_SecondsPerCount = 1.0 / (double) countsPerSec;
}

StopWatch::~StopWatch()
{}

// Returns the total time elapsed since reset() was called, NOT counting any
// time when the clock is stopped.
double StopWatch::GetGameTime() const
{


	// If we are stopped, do not count the time that has passed since we stopped.
	//
	// ----*---------------*------------------------------*------> time
	//  mBaseTime       mStopTime                      mCurrTime

	if( m_bStopped )
	{
		return (double) (((m_StopTime - m_PausedTime) - m_BaseTime) * m_SecondsPerCount);
	}

	// The distance mCurrTime - mBaseTime includes paused time,
	// which we do not want to count.  To correct this, we can subtract 
	// the paused time from mCurrTime:  
	//
	//  (mCurrTime - mPausedTime) - mBaseTime 
	//
	//                     |<-------d------->|
	// ----*---------------*-----------------*------------*------> time
	//  mBaseTime       mStopTime        startTime     mCurrTime

	else
	{
		//Bart: Get current time
		QueryPerformanceCounter((LARGE_INTEGER*) &m_CurrTime);
		return (double) (((m_CurrTime - m_PausedTime) - m_BaseTime) * m_SecondsPerCount);
	}
}

double StopWatch::GetDeltaTime() const
{
	return (double) m_DeltaTime;
}

void StopWatch::Reset()
{
	__int64 currTime;
	QueryPerformanceCounter((LARGE_INTEGER*) &currTime);

	m_BaseTime = currTime;
	m_PrevTime = currTime;
	m_StopTime = 0;
	m_PausedTime = 0;
	m_bStopped = false;
}

void StopWatch::Start()
{
	__int64 startTime;
	QueryPerformanceCounter((LARGE_INTEGER*) &startTime);


	// Accumulate the time elapsed between stop and start pairs.
	//
	//                     |<-------d------->|
	// ----*---------------*-----------------*------------> time
	//  mBaseTime       mStopTime        startTime     

	if( m_bStopped )
	{
		m_PausedTime += (startTime - m_StopTime);	
		m_StopTime = 0;
		m_bStopped  = false;
	}
}

void StopWatch::Stop()
{
	if( !m_bStopped )
	{
		__int64 currTime;
		QueryPerformanceCounter((LARGE_INTEGER*) &currTime);

		m_StopTime = currTime;
		m_bStopped  = true;
	}
}

void StopWatch::Tick()
{
	if( m_bStopped )
	{
		m_DeltaTime = 0.0;
		return;
	}

	__int64 currTime;
	QueryPerformanceCounter((LARGE_INTEGER*) &currTime);
	m_CurrTime = currTime;

	// Time difference between this frame and the previous.
	m_DeltaTime = (m_CurrTime - m_PrevTime - m_PausedTime) * m_SecondsPerCount;

	// Force nonnegative.  The DXSDK's CDXUTTimer mentions that if the 
	// processor goes into a power save mode or we get shuffled to another
	// processor, then mDeltaTime can be negative.
	if(m_DeltaTime < 0.0)
	{
		m_DeltaTime = 0.0;
	}

	// Prepare for next frame.
	m_PrevTime = m_CurrTime;
	m_PausedTime = 0;

} 

bool StopWatch::IsStopped() const
{ 
	return m_bStopped; 
}

#define FILE_LINE (String(__FILE__) + String(':') + String(__LINE__) + String(" "))

//---------------------------
// Bitmap methods
//---------------------------

// Load an Bitmap using a filename
Bitmap::Bitmap(const String& fileName) :
	m_BitmapPtr(nullptr), m_ConvertorPtr(nullptr), m_Opacity(1.0), m_ResourceID(0),
	m_FileName(fileName)
{
	ID2D1RenderTarget* renderTargetPtr = GameEngine::GetSingleton()->GetHwndRenderTarget();
	IWICImagingFactory* iWICFactoryPtr = GameEngine::GetSingleton()->GetWICImagingFactory();

	HRESULT hr = LoadBitmapFromFile(renderTargetPtr, iWICFactoryPtr, m_FileName, 0, 0);
	if (SUCCEEDED(hr))
	{
		// Create a Direct2D bitmap from the WIC bitmap.
		hr = renderTargetPtr->CreateBitmapFromWicBitmap(m_ConvertorPtr, &m_BitmapPtr);
	}

	if(FAILED(hr))
	{
		//show messagebox and leave the program
		GameEngine::GetSingleton()->MessageBox(FILE_LINE + String("IMAGE LOADING ERROR File ") + fileName);
		exit(-1);
	}
}

// Load an Bitmap using a resourceID
Bitmap::Bitmap(HINSTANCE hInstance, int resourceID) :
m_BitmapPtr(nullptr), m_ConvertorPtr(nullptr), m_Opacity(1), m_ResourceID(resourceID)
{
	ID2D1RenderTarget* renderTargetPtr = GameEngine::GetSingleton()->GetHwndRenderTarget();
	IWICImagingFactory* iWICFactoryPtr = GameEngine::GetSingleton()->GetWICImagingFactory();

	HRESULT hr = LoadResourceBitmap(renderTargetPtr, iWICFactoryPtr, hInstance, (unsigned int)resourceID, String("IMAGE"));
	if (SUCCEEDED(hr))
	{
		//Create a Direct2D bitmap from the WIC bitmap.
		hr = renderTargetPtr->CreateBitmapFromWicBitmap(m_ConvertorPtr, &m_BitmapPtr);
	}

	if (FAILED(hr))
	{
		//show messagebox 
		GameEngine::GetSingleton()->MessageBox(FILE_LINE + String("RESOURCE IMAGE LOADING ERROR File. ID: ") + String(resourceID));
		exit(-1);
	}
}

// Load an Bitmap using a resource_t
Bitmap::Bitmap(const resource_t &res) :
m_BitmapPtr(nullptr), m_ConvertorPtr(nullptr), m_Opacity(1), m_ResourceID()
{
	ID2D1RenderTarget* renderTargetPtr = GameEngine::GetSingleton()->GetHwndRenderTarget();
	IWICImagingFactory* iWICFactoryPtr = GameEngine::GetSingleton()->GetWICImagingFactory();

	HRESULT hr = LoadResourceBitmap(iWICFactoryPtr, res);
	if (SUCCEEDED(hr))
	{
		//Create a Direct2D bitmap from the WIC bitmap.
		hr = renderTargetPtr->CreateBitmapFromWicBitmap(m_ConvertorPtr, &m_BitmapPtr);
	}

	if (FAILED(hr))
	{
		//show messagebox 
		GameEngine::GetSingleton()->MessageBox(FILE_LINE + String("RESOURCE IMAGE LOADING ERROR File."));
		exit(-1);
	}
}

Bitmap::~Bitmap()
{
	m_BitmapPtr->Release();
	m_ConvertorPtr->Release();
}

HRESULT Bitmap::LoadResourceBitmap(ID2D1RenderTarget* renderTargetPtr, IWICImagingFactory* wICFactoryPtr, HINSTANCE hInstance, unsigned int resourceNumber, const String& resourceTypeRef)
{
	HRESULT hr = S_OK;
	IWICBitmapDecoder* decoderPtr = nullptr;
	IWICBitmapFrameDecode* sourcePtr = nullptr;
	IWICStream* streamPtr = nullptr;

	HRSRC imageResHandle = 0;
	HGLOBAL imageResDataHandle = 0;
	void* bitmapFilePtr = nullptr;
	DWORD imageFileSize = 0;

	hInstance = hInstance ? hInstance : GetModuleHandle(nullptr);

	// Locate the resource. http://msdn.microsoft.com/en-us/library/ms648042(VS.85).aspx
	imageResHandle = FindResource(hInstance, MAKEINTRESOURCE(resourceNumber), resourceTypeRef.C_str());

	hr = imageResHandle ? S_OK : E_FAIL;
	if (SUCCEEDED(hr))
	{
		// Load the resource.
		imageResDataHandle = LoadResource(hInstance, imageResHandle);

		hr = imageResDataHandle ? S_OK : E_FAIL;
	}

	if (SUCCEEDED(hr))
	{
		// Lock it to get a system memory pointer.
		bitmapFilePtr = LockResource(imageResDataHandle);

		hr = bitmapFilePtr ? S_OK : E_FAIL;
	}

	if (SUCCEEDED(hr))
	{
		// Calculate the size.
		imageFileSize = SizeofResource(hInstance, imageResHandle);

		hr = imageFileSize ? S_OK : E_FAIL;
	}

	if (SUCCEEDED(hr))
	{
		// Create a WIC stream to map onto the memory.
		hr = wICFactoryPtr->CreateStream(&streamPtr);
	}

	if (SUCCEEDED(hr))
	{
		// Initialize the stream with the memory pointer and size.
		hr = streamPtr->InitializeFromMemory(reinterpret_cast<BYTE*>(bitmapFilePtr), imageFileSize);
	}

	if (SUCCEEDED(hr))
	{
		// Create a decoder for the stream.
		hr = wICFactoryPtr->CreateDecoderFromStream(streamPtr, NULL, WICDecodeMetadataCacheOnLoad, &decoderPtr);
	}

	if (SUCCEEDED(hr))
	{
		// Create the initial frame.
		hr = decoderPtr->GetFrame(0, &sourcePtr);
	}

	if (SUCCEEDED(hr))
	{
		// Convert the image format to 32bppPBGRA
		// (DXGI_FORMAT_B8G8R8A8_UNORM + D2D1_ALPHA_MODE_PREMULTIPLIED).
		hr = wICFactoryPtr->CreateFormatConverter(&m_ConvertorPtr);
	}

	if (SUCCEEDED(hr))
	{
		hr = m_ConvertorPtr->Initialize(sourcePtr, GUID_WICPixelFormat32bppPBGRA, WICBitmapDitherTypeNone, NULL, 0.f, WICBitmapPaletteTypeMedianCut);
	}

	if (decoderPtr != nullptr) decoderPtr->Release();
	if (sourcePtr != nullptr)  sourcePtr->Release();
	if (streamPtr != nullptr)  streamPtr->Release();

	return hr;
}

HRESULT Bitmap::LoadResourceBitmap(IWICImagingFactory* wICFactoryPtr, const resource_t &resource)
{
	HRESULT hr = S_OK;

	hr = resource.data ? S_OK : E_FAIL;

	IWICStream* streamPtr = nullptr;
	IWICBitmapDecoder* decoderPtr = nullptr;
	IWICBitmapFrameDecode* sourcePtr = nullptr;

	if (SUCCEEDED(hr))
	{
		hr = wICFactoryPtr->CreateStream(&streamPtr);
	}
	if (SUCCEEDED(hr))
	{
		hr = streamPtr->InitializeFromMemory(const_cast<unsigned char*>(resource.data), resource.size);
	}
	if (SUCCEEDED(hr))
	{
		hr = wICFactoryPtr->CreateDecoderFromStream(
			streamPtr,
			nullptr,
			WICDecodeOptions::WICDecodeMetadataCacheOnLoad,
			&decoderPtr);
	}
	if (SUCCEEDED(hr))
	{
		hr = decoderPtr->GetFrame(0, &sourcePtr);
	}
	if (SUCCEEDED(hr))
	{
		hr = wICFactoryPtr->CreateFormatConverter(&m_ConvertorPtr);
	}
	if (SUCCEEDED(hr))
	{
		hr = m_ConvertorPtr->Initialize(sourcePtr,
			GUID_WICPixelFormat32bppPBGRA,
			WICBitmapDitherTypeNone,
			NULL,
			0.f,
			WICBitmapPaletteTypeMedianCut);
	}

	if (streamPtr != nullptr)  streamPtr->Release();
	if (decoderPtr != nullptr) decoderPtr->Release();
	if (sourcePtr != nullptr)  sourcePtr->Release();
	return hr;
}

HRESULT Bitmap::LoadBitmapFromFile(ID2D1RenderTarget *renderTargetPtr, IWICImagingFactory *wICFactoryPtr, const String& uriRef, UINT destinationWidth, UINT destinationHeight)
{
	IWICBitmapDecoder*		decoderPtr = nullptr;
	IWICBitmapFrameDecode*	sourcePtr = nullptr;
	IWICBitmapScaler*		scalerPtr = nullptr;
	//CreateDecoderFromFilename->first param HAS TO BE LPCWSTR
	tstring tUri(uriRef.C_str());
	wstring wUri(tUri.begin(), tUri.end());
	HRESULT hr = wICFactoryPtr->CreateDecoderFromFilename(wUri.c_str(), NULL, GENERIC_READ, WICDecodeMetadataCacheOnLoad, &decoderPtr);

	if (SUCCEEDED(hr))
	{
		// Create the initial frame.
		hr = decoderPtr->GetFrame(0, &sourcePtr);
	}
	if (SUCCEEDED(hr))
	{
		// Convert the image format to 32bppPBGRA
		// (DXGI_FORMAT_B8G8R8A8_UNORM + D2D1_ALPHA_MODE_PREMULTIPLIED).
		hr = wICFactoryPtr->CreateFormatConverter(&m_ConvertorPtr);
	}

	if (SUCCEEDED(hr))
	{
		// If a new width or height was specified, create an
		// IWICBitmapScaler and use it to resize the image.
		if (destinationWidth != 0 || destinationHeight != 0)
		{
			UINT originalWidth, originalHeight;
			hr = sourcePtr->GetSize(&originalWidth, &originalHeight);
			if (SUCCEEDED(hr))
			{
				if (destinationWidth == 0)
				{
					FLOAT scalar = (FLOAT) destinationHeight / (FLOAT) originalHeight;
					destinationWidth = (UINT) (scalar * (FLOAT) originalWidth);
				}
				else if (destinationHeight == 0)
				{
					FLOAT scalar = (FLOAT) destinationWidth / (FLOAT) originalWidth;
					destinationHeight = (UINT) (scalar * (FLOAT) originalHeight);
				}

				hr = wICFactoryPtr->CreateBitmapScaler(&scalerPtr);
				if (SUCCEEDED(hr))
				{
					hr = scalerPtr->Initialize(sourcePtr, destinationWidth, destinationHeight, WICBitmapInterpolationModeCubic);
				}
				if (SUCCEEDED(hr))
				{
					hr = m_ConvertorPtr->Initialize(scalerPtr, GUID_WICPixelFormat32bppPBGRA, WICBitmapDitherTypeNone, NULL, 0.f, WICBitmapPaletteTypeMedianCut);
				}
			}
		}
		else // Don't scale the image.
		{
			hr = m_ConvertorPtr->Initialize(sourcePtr, GUID_WICPixelFormat32bppPBGRA, WICBitmapDitherTypeNone, NULL, 0.f, WICBitmapPaletteTypeMedianCut);
		}
	}

	if (decoderPtr != nullptr) decoderPtr->Release();
	if (sourcePtr != nullptr)  sourcePtr->Release();
	if (scalerPtr != nullptr)  scalerPtr->Release();

	return hr;
}

ID2D1Bitmap* Bitmap::GetBitmapPtr() const
{ 
	return m_BitmapPtr;
}

int Bitmap::GetWidth() const
{ 
	if (this == nullptr) MessageBoxA(NULL, "Bitmap::GetWidth() called from a pointer that is a nullptr\nThe MessageBox that will appear after you close this MessageBox is the default error message from visual studio.", "GameEngine says NO", MB_OK);
	return m_BitmapPtr->GetPixelSize().width;
}

int	Bitmap::GetHeight() const
{ 
	if (this == nullptr) MessageBoxA(NULL, "Bitmap::GetHeight() called from a pointer that is a nullptr\nThe MessageBox that will appear after you close this MessageBox is the default error message from visual studio.", "GameEngine says NO", MB_OK);
	return m_BitmapPtr->GetPixelSize().height;
}

double Bitmap::GetOpacity() const
{
	if (this == nullptr) MessageBoxA(NULL, "Bitmap::GetOpacity() called from a pointer that is a nullptr\nThe MessageBox that will appear after you close this MessageBox is the default error message from visual studio.", "GameEngine says NO", MB_OK);
	return m_Opacity;
}

void Bitmap::SetOpacity(double opacity)
{
	if (this == nullptr) MessageBoxA(NULL, "Bitmap::SetOpacity() called from a pointer that is a nullptr\nThe MessageBox that will appear after you close this MessageBox is the default error message from visual studio.", "GameEngine says NO", MB_OK);
	m_Opacity = opacity;
}

void Bitmap::SetTransparencyColor(COLOR transparentColor)
{
	if (this == nullptr) MessageBoxA(NULL, "Bitmap::SetTransparencyColor() called from a pointer that is a nullptr\nThe MessageBox that will appear after you close this MessageBox is the default error message from visual studio.", "GameEngine says NO", MB_OK);

	COLORREF color = RGB(transparentColor.red, transparentColor.green, transparentColor.blue);
	UINT width = 0, height = 0;
	WICPixelFormatGUID* pPixelFormatPtr = nullptr;
	m_ConvertorPtr->GetPixelFormat(pPixelFormatPtr);
	m_ConvertorPtr->GetSize(&width, &height);
	UINT bitmapStride = 4 * width;
	UINT size = width * height * 4;
	unsigned char* pixelsPtr = new unsigned char[size]; // create 32 bit buffer
	m_ConvertorPtr->CopyPixels(NULL, bitmapStride, size, pixelsPtr);

	for (unsigned int count = 0; count < width * height; ++count)
	{
		if (RGB(pixelsPtr[count * 4 + 2], pixelsPtr[count * 4 + 1], pixelsPtr[count * 4 ]) == color) // if the color of this pixel == transparency color
		{
			((int*) pixelsPtr)[count] = 0; // set all four values to zero, this assumes sizeof(int) == 4 on this system
			// setting values to zero means premultiplying the RGB values to an alpha of 0
		}
	}

	//assign modified pixels to bitmap
	IWICImagingFactory* iWICFactoryPtr = GameEngine::GetSingleton()->GetWICImagingFactory();
	IWICBitmap* iWICBitmapPtr = nullptr;
	HRESULT hr = iWICFactoryPtr->CreateBitmapFromMemory(width, height, GUID_WICPixelFormat32bppPBGRA, bitmapStride, size, pixelsPtr, &iWICBitmapPtr);
	delete[] pixelsPtr; //destroy buffer
	if(hr==S_OK)
	{
		ID2D1RenderTarget *renderTargetPtr = GameEngine::GetSingleton()->GetHwndRenderTarget();
		if (m_BitmapPtr != nullptr) m_BitmapPtr->Release();
		renderTargetPtr->CreateBitmapFromWicBitmap(iWICBitmapPtr, &m_BitmapPtr);
		iWICBitmapPtr->Release();
	}
} 


//---------------------------
// Font methods
//---------------------------
Font::Font(IDWriteTextFormat *textFormatPtr) : m_TextFormatPtr(textFormatPtr)
{}

Font::Font(const String& fontName, float size)
{
	tstring temp(fontName.C_str());
	assert(fontName.Length() == temp.size());
	wstring str(temp.begin(), temp.end());
	LoadTextFormat(GameEngine::GetSingleton()->GetDWriteFactory(), str.c_str(), size);
}

Font::Font(IDWriteFactory *factory, const String& fontName, float size)
{
	tstring temp(fontName.C_str());
	assert(fontName.Length() == temp.size());
	wstring str(temp.begin(), temp.end());
	LoadTextFormat(factory, str.c_str(), size);
}


Font::~Font(void)
{
	m_TextFormatPtr->Release();
}

void Font::LoadTextFormat(IDWriteFactory *factory, const wchar_t* fontName, float size)
{
	HRESULT hr;
	// Create a DirectWrite text format object.
	hr = factory->CreateTextFormat(fontName,	NULL, DWRITE_FONT_WEIGHT_NORMAL, DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, size, L"", &m_TextFormatPtr);

	if (SUCCEEDED(hr))
	{
		// align left and top the text horizontally and vertically.
		m_TextFormatPtr->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_LEADING);
		m_TextFormatPtr->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_NEAR);
	}
	else
	{
		MessageBoxW(NULL, fontName, L"FONT BUILDING ERROR", MB_ICONERROR);
		exit(-1);
	}
}

IDWriteTextFormat* Font::GetTextFormat() const
{
	return m_TextFormatPtr;
}

void Font::SetAlignHLeft()
{
	m_TextFormatPtr->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_LEADING);
}

void Font::SetAlignHCenter()
{
	m_TextFormatPtr->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
}

void Font::SetAlignHRight()
{
	m_TextFormatPtr->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_TRAILING);
}

void Font::SetAlignVTop()
{
	m_TextFormatPtr->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_NEAR);
}

void Font::SetAlignVCenter()
{
	m_TextFormatPtr->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
}

void Font::SetAlignVBottom()
{
	m_TextFormatPtr->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_FAR);
}


//-----------------------------------------------------------------
// SVGLoader Class
// http://www.digitalartsandentertainment.be/
//-----------------------------------------------------------------
//-ID--------------------------------------------------------------
// WINDOWS8-VM
// yourw_000
// 10/25/2014 11:43:59 PM
// ac93725f-ac34-424a-a67c-cc1077c46f72
//-----------------------------------------------------------------
// This ifdef block is here because in the 1st year students still need to learn what it means/put it in themselves. In the 2nd year engine it is defined in GameDefines.h
#ifdef _UNICODE
#define tifstream wifstream
#else
#define tifstream ifstream
#endif

SVGLoader::SVGLoader()
{}

SVGLoader::~SVGLoader()
{}

bool SVGLoader::LoadGeometryFromSvgFile(const String& svgFilePathRef, ID2D1Geometry*& geometryPtrRef)
{
	// open the file, close if not found
	tifstream svgFile(svgFilePathRef.C_str());

	if (!svgFile) 
	{
		GameEngine::GetSingleton()->MessageBox(String("Failed to load geometry from file ") + svgFilePathRef);
		return false;
	}
	else
	{
		// read the file
		tstring sLine;
		tstring svgText;
		while (!svgFile.eof())
		{
			getline(svgFile, sLine);
			svgText += sLine;
		}

		// close the file
		svgFile.close();

		// extract the transform information, if present
		tstring sTransformInfo;
		bool result = ExtractTransformInformation(svgText, sTransformInfo);

		// extract the geometry information, exit if not found
		tstring sGeometryInfo;
		result = ExtractPathInformation(svgText, sGeometryInfo);
		if (result == false)
		{			
			GameEngine::GetSingleton()->MessageBox(String("Malformed geometry information in file ") + svgFilePathRef);
			return false;
		}

		// process the geometry information
		return ReadSvgFromData(GameEngine::GetSingleton()->GetD2DFactory(), sTransformInfo, sGeometryInfo, geometryPtrRef);
	}
}

bool SVGLoader::ExtractTransformInformation(tstring& svgTextRef, tstring& sTransformInfoRef)
{
	tstring pattern = _T("transform=");
	tstring::iterator posTransform = search(svgTextRef.begin(), svgTextRef.end(), pattern.begin(), pattern.end());
	if (posTransform == svgTextRef.end()) // d attribute not found, maybe with a space?
	{
		pattern = _T("transform =");
		posTransform = search(svgTextRef.begin(), svgTextRef.end(), pattern.begin(), pattern.end());
	}
	if (posTransform == svgTextRef.end()) // try in caps?
	{
		pattern = _T("TRANSFORM=");
		posTransform = search(svgTextRef.begin(), svgTextRef.end(), pattern.begin(), pattern.end());
	}
	if (posTransform == svgTextRef.end()) // last try
	{
		pattern = _T("TRANSFORM =");
		posTransform = search(svgTextRef.begin(), svgTextRef.end(), pattern.begin(), pattern.end());
	}
	if (posTransform == svgTextRef.end()) // give up
	{
		return false;
	}

	tstring::iterator posOpeningDoubleQuote = find(posTransform, svgTextRef.end(), _T('\"'));
	tstring::iterator posClosingDoubleQuote = find(posOpeningDoubleQuote + 1, svgTextRef.end(), _T('\"'));

	sTransformInfoRef = tstring(posOpeningDoubleQuote + 1, posClosingDoubleQuote);

	return true;
}

bool SVGLoader::ExtractPathInformation(tstring& svgTextRef, tstring& sGeometryInfoRef)
{
	// extract the path information part
	tstring pattern(_T("<path"));
	tstring::iterator posPath = search(svgTextRef.begin(), svgTextRef.end(), pattern.begin(), pattern.end());
	pattern = _T(" d=");
	tstring::iterator posD = search(posPath, svgTextRef.end(), pattern.begin(), pattern.end());
	if (posD == svgTextRef.end()) // d attribute not found, maybe with a space?
	{
		pattern = _T(" d =");
		posD = search(posPath, svgTextRef.end(), pattern.begin(), pattern.end());
	}
	if (posD == svgTextRef.end()) // try in caps?
	{
		pattern = _T(" D=");
		posD = search(posPath, svgTextRef.end(), pattern.begin(), pattern.end());
	}
	if (posD == svgTextRef.end()) // last try
	{
		pattern = _T(" D =");
		posD = search(posPath, svgTextRef.end(), pattern.begin(), pattern.end());
	}
	if (posD == svgTextRef.end()) // give up
	{
		return false;
	}

	tstring::iterator posOpeningDoubleQuote = find(posD, svgTextRef.end(), _T('\"'));
	tstring::iterator posClosingDoubleQuote = find(posOpeningDoubleQuote + 1, svgTextRef.end(), _T('\"'));

	sGeometryInfoRef = tstring(posOpeningDoubleQuote + 1, posClosingDoubleQuote);

	return true;
}

// Points are transformed by groups into the same space.
bool SVGLoader::ReadSvgFromData(ID2D1Factory* factoryPtr, tstring& sTransformInfoRef, tstring& sPathInfoRef, ID2D1Geometry*& geometryPtrRef)
{
	std::vector<ID2D1Geometry*> outGeometryArr;

	HRESULT hr;

	// parse the transform information
	MATRIX3X2 pathTransform = ReadTransform(sTransformInfoRef);

	// parse the geometry information
	ID2D1PathGeometry* pathGeometryPtr;
	bool result = ReadSvgPath(factoryPtr, sPathInfoRef, pathGeometryPtr);
	if( !result ) 
	{
		GameEngine::GetSingleton()->MessageBox(String("SVG path read failed"));
		return false;
	}


	ID2D1TransformedGeometry* transformedGeometryPtr;
	hr = factoryPtr->CreateTransformedGeometry(pathGeometryPtr, pathTransform.ToMatrix3x2F(), &transformedGeometryPtr);
	if( FAILED(hr) ) 
	{
		GameEngine::GetSingleton()->MessageBox(String("CreateTransformedGeometry failed"));
		return false;
	}
	//release the original geometry, thus preventing Live object on exit
	pathGeometryPtr->Release();

	outGeometryArr.push_back(transformedGeometryPtr);

	return GetGeometryOrGroup(factoryPtr, outGeometryArr, geometryPtrRef);
}

bool SVGLoader::GetGeometryOrGroup(ID2D1Factory* factoryPtr, std::vector<ID2D1Geometry*>& childrenRef, ID2D1Geometry*& geometryPtrRef)
{
	if( !childrenRef.empty() )
	{
		if( childrenRef.size() == 1 )
		{
			geometryPtrRef = childrenRef[0];
		}
		else
		{
			ID2D1GeometryGroup* geometryGroupPtr;
			HRESULT hr = factoryPtr->CreateGeometryGroup(D2D1_FILL_MODE_WINDING, &childrenRef[0], childrenRef.size(), &geometryGroupPtr);
			if( FAILED(hr) ) 
			{
				GameEngine::GetSingleton()->MessageBox(String("CreateTransformedGeometry failed"));
				return false;
			}

			geometryPtrRef = geometryGroupPtr;
		}
	}

	return true;
}

MATRIX3X2 SVGLoader::ReadTransform(tstring& sTransformInfoRef)
{
	int argCount;
	MATRIX3X2 matrix;

	if(sTransformInfoRef != _T(""))
	{
		switch(sTransformInfoRef.c_str()[0])
		{
		case _T('m'):
			_stscanf_s(sTransformInfoRef.c_str(), _T("matrix(%lf,%lf,%lf,%lf,%lf,%lf)"), &matrix.dirX.x, &matrix.dirX.y, &matrix.dirY.x, &matrix.dirY.y, &matrix.orig.x, &matrix.orig.y);
			break;

		case _T('t'):
			argCount = _stscanf_s(sTransformInfoRef.c_str(), _T("translate(%lf,%lf)"), &matrix.orig.x, &matrix.orig.y);
			break;

		case _T('s'):
			argCount = _stscanf_s(sTransformInfoRef.c_str(), _T("scale(%lf,%lf)"), &matrix.dirX.x, &matrix.dirY.y);

			if( argCount == 1 )
			{
				matrix.dirY.y = matrix.dirX.x;
			}
			break;

		case _T('r'):
			{
				double angle;
				DOUBLE2 center;
				argCount = _stscanf_s(sTransformInfoRef.c_str(), _T("rotate(%lf,%lf,%lf)"), &angle, &center.x, &center.y);

				switch( argCount )
				{
				case 1:
					matrix = MATRIX3X2::CreateRotationMatrix(angle * M_PI / 180);
					break;
				case 3:
					matrix = MATRIX3X2::CreateTranslationMatrix(-center) * MATRIX3X2::CreateRotationMatrix(angle * M_PI / 180) * MATRIX3X2::CreateTranslationMatrix(center);
					break;
				}
			}
			break;

		default:
			GameEngine::GetSingleton()->MessageBox(String("unsupported transform attribute"));
			break;
		}
	}

	return matrix;
}

bool SVGLoader::ReadSvgPath(ID2D1Factory* factoryPtr, tstring& sPathInfoRef, ID2D1PathGeometry*& pathGeometryPtrRef)
{
	HRESULT hr ;

	// Create path geometry
	hr = factoryPtr->CreatePathGeometry(&pathGeometryPtrRef);
	if( FAILED(hr) )
	{
		pathGeometryPtrRef->Release();
		GameEngine::GetSingleton()->MessageBox(String("Failed to create path geometry"));
		return false;
	}

	// Write to the path geometry using the geometry sink.
	ID2D1GeometrySink* geometrySinkPtr = nullptr;
	hr = pathGeometryPtrRef->Open(&geometrySinkPtr);
	if( FAILED(hr) )
	{
		geometrySinkPtr->Release();
		pathGeometryPtrRef->Release();
		GameEngine::GetSingleton()->MessageBox(String("Failed to open path geometry"));
		return false;
	}

	// Use streamstream for parsing
	tstringstream ss(sPathInfoRef);

	TCHAR cmd = 0;
	tstring svgCmds(_T("mMZzLlHhVvCcSsQqTtAa"));
	DOUBLE2 cursor;
	DOUBLE2 abscur;
	DOUBLE2 startPoint;//At the end of the z command, the new current point is set to the initial point of the current subpath.

	union
	{
		D2D1_BEZIER_SEGMENT cbs;
		D2D1_QUADRATIC_BEZIER_SEGMENT qbs;
	};

	bool isOpen = true;

	while(true)
	{
		TCHAR c;
		ss >> c;

		if( ss.eof() )
			break;

		if(_tcschr(svgCmds.c_str(), c) != 0 )
		{
			cmd = c;
		}
		else
		{
			ss.putback(c);
		}

		switch( cmd )
		{
		case _T('Z'):
		case _T('z'):
			geometrySinkPtr->EndFigure(D2D1_FIGURE_END_CLOSED);
			cursor = startPoint;//relative path: new point is set to the initial statpoint of the current path
			isOpen = true;
			break;

		case _T('M'):
		case _T('m'):
			if( isOpen )
			{
				cursor = FirstSvgPoint(ss, cursor, cmd, isOpen, true);
				startPoint = cursor;//record startpoint, cursor is set back to startPoint when path closes
				cbs.point2 = cursor.ToPoint2F();
				geometrySinkPtr->BeginFigure(cbs.point2, D2D1_FIGURE_BEGIN_FILLED);
				isOpen = false;
				break;
			}
			// Fallthrough when isOpen
		case _T('L'):
		case _T('l'):
			cbs.point2 = NextSvgPoint(ss, cursor, cmd, isOpen, true).ToPoint2F() ;
			geometrySinkPtr->AddLine(cbs.point2);
			break;

		case _T('h'):
		case _T('H'):
			cbs.point2 = NextSvgCoordX(ss, cursor, cmd, isOpen).ToPoint2F() ;
			geometrySinkPtr->AddLine(cbs.point2);
			break;

		case _T('v'):
		case _T('V'):
			cbs.point2 = NextSvgCoordY(ss, cursor, cmd, isOpen).ToPoint2F();
			geometrySinkPtr->AddLine(cbs.point2);
			break;

		case _T('C'):
		case _T('c'):
			cbs.point1 = NextSvgPoint(ss, cursor, cmd, isOpen, false).ToPoint2F();
			cbs.point2 = NextSvgPoint(ss, cursor, cmd, isOpen, false).ToPoint2F();
			cbs.point3 = NextSvgPoint(ss, cursor, cmd, isOpen, true).ToPoint2F();
			geometrySinkPtr->AddBezier(cbs);
			break;

		case _T('S'):
		case _T('s'):
			abscur = cursor;
			cbs.point1.x = (FLOAT)(abscur.x + (abscur.x - cbs.point2.x));
			cbs.point1.y = (FLOAT)(abscur.y + (abscur.y - cbs.point2.y));
			cbs.point2 = NextSvgPoint(ss, cursor, cmd, isOpen, false).ToPoint2F();
			cbs.point3 = NextSvgPoint(ss, cursor, cmd, isOpen, true).ToPoint2F();
			geometrySinkPtr->AddBezier(cbs);
			break;

		case _T('Q'):
		case _T('q'):
			qbs.point1 = NextSvgPoint(ss, cursor, cmd, isOpen, false).ToPoint2F();
			qbs.point2 = NextSvgPoint(ss, cursor, cmd, isOpen, true).ToPoint2F();
			geometrySinkPtr->AddQuadraticBezier(qbs);
			break;

		case _T('T'):
		case _T('t'):
			abscur = cursor;
			qbs.point1.x = (FLOAT)((abscur.x + (abscur.x - qbs.point2.x)));
			qbs.point1.y = (FLOAT)((abscur.y + (abscur.y - qbs.point2.y)));
			qbs.point2 = NextSvgPoint(ss, cursor, cmd, isOpen, true).ToPoint2F();
			geometrySinkPtr->AddQuadraticBezier(qbs);
			break;

		case _T('A'):
		case _T('a'):
			// (rx ry x-axis-rotation large-arc-flag sweep-flag x y)+	
			// Draws an elliptical arc from the current point to (x, y). 
			// The size and orientation of the ellipse are defined by two radii (rx, ry) and an x-axis-rotation, 
			// which indicates how the ellipse as a whole is rotated relative to the current coordinate system. 
			// The center (cx, cy) of the ellipse is calculated automatically to satisfy the constraints imposed by the other parameters. 
			// large-arc-flag and sweep-flag contribute to the automatic calculations and help determine how the arc is drawn.
			{
				OutputDebugString(String("WARNING: SVG Arcs not supported yet\n"));
				D2D1_ARC_SEGMENT arc;
				arc.size.width = (float) ReadSvgValue(ss, true);
				arc.size.height = (float) ReadSvgValue(ss, true);
				arc.rotationAngle = (float) ReadSvgValue(ss, true);
				arc.arcSize = (D2D1_ARC_SIZE) (int) ReadSvgValue(ss, true);
				arc.sweepDirection = (D2D1_SWEEP_DIRECTION) (int) ReadSvgValue(ss, true);
				cbs.point2 = arc.point = NextSvgPoint(ss, cursor, cmd, isOpen, true).ToPoint2F();
				geometrySinkPtr->AddArc(arc);
			}
			break;

		default:
			GameEngine::GetSingleton()->MessageBox(String("%c is not a supported SVG command"));
			return false;
		}
	}

	if(!isOpen)
	{
		geometrySinkPtr->EndFigure(D2D1_FIGURE_END_CLOSED);
	}

	geometrySinkPtr->Close();
	geometrySinkPtr->Release();

	return true;
}

// Replace all whitespace by space.
TCHAR SVGLoader::WhiteSpaceMapper(TCHAR c)
{
	switch( c )
	{
	case _T('\n'):
	case _T('\r'):
	case _T('\t'):
		return _T(' ');

	default:
		return c;
	}
}

// Skips any optional commas in the stream
// SVG has a really funky format,
// not sure this code works for all cases.
// TODO: Test cases!
void SVGLoader::SkipSvgComma(tstringstream& ssRef, bool isRequired)
{
	while(true)
	{
		TCHAR c = ssRef.get();

		if( ssRef.eof() )
		{
			if( isRequired ) GameEngine::GetSingleton()->MessageBox(String("expected comma or whitespace"));
			break;
		}

		if( c==_T(',') )
			return;

		if( !isspace(c) )
		{
			ssRef.unget();
			return;
		}
	} 
}

double SVGLoader::ReadSvgValue(tstringstream& ssRef, double defaultValue)
{
	double s;
	ssRef >> s;

	if( ssRef.eof() )
	{
		s = defaultValue;
	}
	else
	{
		SkipSvgComma(ssRef, false);
	}

	return s;
}

double SVGLoader::ReadSvgValue(tstringstream& ssRef, bool separatorRequired)
{
	double s;
	ssRef >> s;
	SkipSvgComma(ssRef, separatorRequired);
	return s;
}

// Reads a single point
DOUBLE2 SVGLoader::ReadSvgPoint(tstringstream& ssRef)
{
	DOUBLE2 p;
	p.x = ReadSvgValue(ssRef, true);
	p.y = ReadSvgValue(ssRef, false);
	return p;
}

DOUBLE2 SVGLoader::FirstSvgPoint(tstringstream& ssRef, DOUBLE2& cursor, TCHAR cmd, bool isOpen, bool advance)
{
	if( !isOpen ) GameEngine::GetSingleton()->MessageBox(String("expected 'Z' or 'z' command"));

	DOUBLE2 p = ReadSvgPoint(ssRef);

	if( islower(cmd) )
	{
		// Relative point
		p = cursor + p;
	}

	if( advance )
	{
		cursor = p;
	}

	return p;
}
// Read the next point, 
// taking into account relative and absolute positioning.
// Advances the cursor if requested.
// Throws an exception if the figure is not open
DOUBLE2 SVGLoader::NextSvgPoint(tstringstream& ssRef, DOUBLE2& cursor, TCHAR cmd, bool isOpen, bool advance)
{
	if( isOpen ) GameEngine::GetSingleton()->MessageBox(String("expected 'M' or 'm' command"));

	DOUBLE2 p = ReadSvgPoint(ssRef);

	if( islower(cmd) )
	{
		// Relative point
		p = cursor + (p - DOUBLE2());
	}

	if( advance )
	{
		cursor = p;
	}

	return p;
}

// Reads next point, given only the new x coordinate 
DOUBLE2 SVGLoader::NextSvgCoordX(tstringstream& ssRef, DOUBLE2& cursor, TCHAR cmd, bool isOpen)
{
	if( isOpen )
		GameEngine::GetSingleton()->MessageBox(String("expected 'M' or 'm' command"));

	double c;
	ssRef >> c;

	if( islower(cmd) )
	{
		// Relative point
		cursor += DOUBLE2(c, 0);
	}
	else
	{
		cursor.x = c;
	}

	return cursor;
}

// Reads next point, given only the new y coordinate 
DOUBLE2 SVGLoader::NextSvgCoordY(tstringstream& ssRef, DOUBLE2& cursor, TCHAR cmd, bool isOpen)
{
	if( isOpen )
		GameEngine::GetSingleton()->MessageBox(String("expected 'M' or 'm' command"));

	double c;
	ssRef >> c;

	if(islower(cmd))
	{
		// Relative point
		cursor += DOUBLE2(0, c);
	}
	else
	{
		cursor.y = c;
	}

	return cursor;
}

bool sortHitOnTime(HIT hit1, HIT hit2)
{
	return hit1.lambda < hit2.lambda;
}


//-----------------------------------------------------------------
// CUBIC methods
//-----------------------------------------------------------------
CUBIC::CUBIC()
{}

CUBIC::CUBIC(DOUBLE2 p0Param, DOUBLE2 p1Param, DOUBLE2 p2Param, DOUBLE2 p3Param) : p0(p0Param), p1(p1Param), p2(p2Param), p3(p3Param)
{}

bool IntersectLines(const DOUBLE2 &a, const DOUBLE2 &b, const DOUBLE2 &c, const DOUBLE2 &d, double& outLambda1, double& outLambda2, double epsilon)
{
	double denominator = (d.y-c.y)*(b.x-a.x)-(d.x-c.x)*(b.y-a.y);

	//If the denominator for the equations for ua is 0 then the two lines are parallel.
	if(abs(denominator) < 1e-6)return false;
		
	double nominator_a = (d.x-c.x)*(a.y-c.y)-(d.y-c.y)*(a.x-c.x);
	double nominator_b = (b.x-a.x)*(a.y-c.y)-(b.y-a.y)*(a.x-c.x);

	outLambda1 = nominator_a / denominator;
	outLambda2 = nominator_b / denominator;

	return true;
}	

bool CUBIC::IntersectLineSegments(const DOUBLE2 &p1, const DOUBLE2 &p2, const DOUBLE2 &q1, const DOUBLE2 &q2, double& outLambda1, double& outLambda2, double epsilon)
{
	bool hit = IntersectLines(p1, p2, q1, q2, outLambda1, outLambda2, epsilon);

	if( hit )
	{
		hit = outLambda1 >= 0 && outLambda1 <= 1 && outLambda2 >= 0 && outLambda2 <= 1;
	}

	return hit;
}

void CUBIC::Split(CUBIC& c0, CUBIC& c1)
{
	DOUBLE2 p01 = Lerp(p0, p1, 0.5);
	DOUBLE2 p12 = Lerp(p1, p2, 0.5);
	DOUBLE2 p23 = Lerp(p2, p3, 0.5);
	DOUBLE2 p02 = Lerp(p01, p12, 0.5);
	DOUBLE2 p13 = Lerp(p12, p23, 0.5);
	DOUBLE2 p03 = Lerp(p02, p13, 0.5);

	c0.p0 = p0;
	c0.p1 = p01;
	c0.p2 = p02;
	c0.p3 = p03;

	c1.p0 = p03;
	c1.p1 = p13;
	c1.p2 = p23;
	c1.p3 = p3;
}

void CUBIC::FitQuads(double squareTolerance, std::vector<DOUBLE2>& qs, int recurse, bool split)
{
	double time1 = 0;
	double time2 = 0;

	if( !split )
	{
		// If the lines are parallel, we must split
		split = !IntersectLines(p0, p1, p2, p3, time1, time2);;
	}

	if( !split )
	{
		// Compute intersection point of p0..p1 and p2..p3
		// This is the control point of the quadratic curve.
		DOUBLE2 q = p0 + time1*(p1 - p0);

		// Measure distance between midpoint on cubic curve [p0,p1,p2,p3] and quadratic curve [p0,q,p3]
		double dx = (4 * q.x + p3.x - 3 * p2.x - 3 * p1.x + p0.x) / 8;
		double dy = (4 * q.y + p3.y - 3 * p2.y - 3 * p1.y + p0.y) / 8;
		double dd = dx * dx + dy * dy;

		// split curve if the quadratic isn't close enough
		split = dd > squareTolerance;

		if( !split )
		{
			// no need to split, stop recursion
			qs.push_back(p0);
			qs.push_back(q);
			qs.push_back(p3);
		}
	}

	if( split )
	{
		if( recurse == 0 )
		{
			qs.push_back(p0);
			qs.push_back(Lerp(p1, p2, 0.5));
			qs.push_back(p3);
		}
		else
		{
			CUBIC c0, c1;
			Split(c0, c1);
			c0.FitQuads(squareTolerance, qs, recurse - 1, false);
			c1.FitQuads(squareTolerance, qs, recurse - 1, false);
		}
	}
}


//-----------------------------------------------------------------
// SimplifiedGeometrySink methods
//-----------------------------------------------------------------
SimplifiedGeometrySink::SimplifiedGeometrySink(ID2D1GeometrySink* baseSink, double flatteningTolerance, std::vector<DOUBLE2>& lines, std::vector<DOUBLE2>& quads) :
m_FlatteningTolerance(flatteningTolerance), m_BaseSink(baseSink), m_Lines(lines), m_Quads(quads)
{}

SimplifiedGeometrySink::~SimplifiedGeometrySink()
{}

HRESULT SimplifiedGeometrySink::QueryInterface(REFIID riid, void** ppvObject)
{
	return E_NOTIMPL;
}

ULONG SimplifiedGeometrySink::AddRef()
{
	return 0;
}

ULONG SimplifiedGeometrySink::Release()
{
	return 0;
}

void SimplifiedGeometrySink::SetFillMode(D2D1_FILL_MODE fillMode) 
{
	if( m_BaseSink )
		m_BaseSink->SetFillMode(fillMode);
}

void SimplifiedGeometrySink::SetSegmentFlags(D2D1_PATH_SEGMENT vertexFlags)
{
	if( m_BaseSink )
		m_BaseSink->SetSegmentFlags(vertexFlags);
}

void SimplifiedGeometrySink::BeginFigure(D2D1_POINT_2F startPoint, D2D1_FIGURE_BEGIN figureBegin) 
{
	m_StartPoint = startPoint;	//Bart: remember, may be needed when endfigure is drawn
	m_Cursor = startPoint;

	if( m_BaseSink )
		m_BaseSink->BeginFigure(startPoint, figureBegin);
}

void SimplifiedGeometrySink::AddLines(CONST D2D1_POINT_2F *points, UINT pointsCount) 
{
	if( m_BaseSink )
		m_BaseSink->AddLines(points, pointsCount);

	for(UINT count = 0; count < pointsCount; ++count )
	{
		m_Lines.push_back(m_Cursor);
		m_Lines.push_back(points[count]);
		m_Cursor = points[count];
	}
}

void SimplifiedGeometrySink::AddBeziers(CONST D2D1_BEZIER_SEGMENT *beziers, UINT beziersCount) 
{
	size_t quadIndex0 = m_Quads.size();

	for(UINT count = 0; count < beziersCount; ++count)
	{
		CUBIC c;
		c.p0 = m_Cursor;
		c.p1 = beziers[count].point1;
		c.p2 = beziers[count].point2;
		c.p3 = beziers[count].point3;
		m_Cursor = beziers[count].point3;
		c.FitQuads(m_FlatteningTolerance*m_FlatteningTolerance, m_Quads);
	}

	size_t quadIndex1 = m_Quads.size();

	if( m_BaseSink )
	{
		for(UINT count = quadIndex0; count < quadIndex1; count += 3)
		{
			D2D1_QUADRATIC_BEZIER_SEGMENT s;
			s.point1 = m_Quads[count + 1].ToPoint2F();
			s.point2 = m_Quads[count + 2].ToPoint2F();
			m_BaseSink->AddQuadraticBezier(&s);
		}
	}
}

void SimplifiedGeometrySink::EndFigure(D2D1_FIGURE_END figureEnd) 
{
	if( m_BaseSink )
		m_BaseSink->EndFigure(figureEnd); 

	if(figureEnd == D2D1_FIGURE_END_CLOSED)
	{
		m_Lines.push_back(m_Cursor);
		m_Lines.push_back(m_StartPoint);
	}
}

HRESULT SimplifiedGeometrySink::Close()
{
	HRESULT hr = S_OK;

	if( m_BaseSink )
	{
		hr = m_BaseSink->Close();
	}

	return hr;
}


//-----------------------------------------------------------------
// HitOutline methods
//-----------------------------------------------------------------
double HitOutline::DBL_NAN = sqrt(-1.0);

HitOutline::HitOutline(ID2D1Geometry* geometryPtr, ID2D1GeometrySink* targetSink, int maxDegree, double flatteningTolerance)
{
	SimplifiedGeometrySink sink(targetSink, flatteningTolerance, m_Lines, m_Quads);

	// TODO: Call Outline first?
	geometryPtr->Simplify(maxDegree >= 2 ? D2D1_GEOMETRY_SIMPLIFICATION_OPTION_CUBICS_AND_LINES : D2D1_GEOMETRY_SIMPLIFICATION_OPTION_LINES, MATRIX3X2().ToMatrix3x2F(), (float) flatteningTolerance, &sink);
}

HitOutline::~HitOutline()
{}

int HitOutline::Raycast(DOUBLE2 p, DOUBLE2 v, double maxLambda, HIT* hitArr, int hitArrSize, double sense)
{
	int hitCount = 0;

	// TODO: Currently very slow, brute force!
	int lineVertexCount = m_Lines.size();
	int quadVertexCount = m_Quads.size();

	double epsilon = 1e-6;

	DOUBLE2 p1 = p;
	DOUBLE2 p2 = p + v;
	DOUBLE2 orig(0, 0);
	double vDv = v.DotProduct(v);
	DOUBLE2 n = v.Orthogonal();

	// Line-line intersections.
	if( lineVertexCount > 0 )
	{
		DOUBLE2* lines = &m_Lines[0];
		//RECT2 constructor is very slow, so define them here and not in the loop
		RECT2 r1,r2;
		for(int count = 0; count < lineVertexCount && hitCount < MAX_HITS; count += 2 )
		{
			// readability: use other name, use reference to prevent using a copy
			DOUBLE2 &q1 = lines[count + 0];
			DOUBLE2 &q2 = lines[count + 1];

			//create two AABB, and check if there is an opening between them
			//reduces the raycast time for large amounts of lines
			r1.left		=std::min(p1.x,p2.x);
			r1.top		=std::min(p1.y,p2.y);
			r1.right	= std::max(p1.x,p2.x);
			r1.bottom	= std::max(p1.y,p2.y);
			r2.left		=std::min(q1.x,q2.x);
			r2.top		=std::min(q1.y,q2.y);
			r2.right	= std::max(q1.x,q2.x);
			r2.bottom	= std::max(q1.y,q2.y);

			bool noIntersect= r1.right < r2.left || r1.left> r2.right || r1.top> r2.bottom || r1.bottom < r2.top;
			if(!noIntersect)
			{
				DOUBLE2 ortho = (q2 - q1).Orthogonal();
				if( (ortho.DotProduct(v) * sense < 0) || sense == 0)
				{
					double lambda1, lambda2;
					if(IntersectLines(p1, p2, q1, q2, lambda1, lambda2))
					{
						if( lambda1 >= 0 && lambda1 < maxLambda && lambda2 >= 0 && lambda2 <= 1 )
						{
							HIT hit;
							hit.lambda = lambda1;
							hit.point = p + lambda1 * v;
							hit.normal = ortho.Normalized();
							m_HitArr[hitCount++] = hit;
						}
					}
				}
			}
		}
	}

	// Line-quadratic intersections.
	if( quadVertexCount > 0 )
	{
		DOUBLE2* quads = &m_Quads[0];
		for(int count = 0; count < quadVertexCount && hitCount < MAX_HITS; count += 3)
		{
			DOUBLE2 q0 = quads[count + 0] - p;
			DOUBLE2 q1 = quads[count + 1] - p;
			DOUBLE2 q2 = quads[count + 2] - p;

			// Hit only possible if:
			// (1) not all points are on same side of ray,
			//     
			// (2) and some points are in front of ray (currently not checked, handled by abc formula)

			double dot_n_q0 = n.DotProduct(q0);
			double dot_n_q1 = n.DotProduct(q1);
			double dot_n_q2 = n.DotProduct(q2);

			if( dot_n_q0 <= 0 && dot_n_q1 <= 0 && dot_n_q2 <= 0 )
				continue;

			if( dot_n_q0 >= 0 && dot_n_q1 >= 0 && dot_n_q2 >= 0 )
				continue;

			double ts[2];
			double a = 2 * dot_n_q1 - dot_n_q0 - dot_n_q2;
			double b = 2 * dot_n_q0 - 2 * dot_n_q1;
			double c = -dot_n_q0;
			int n = SolveQuadratic(a, b, c, ts);

			for(int count2 = 0; count2 < n && hitCount < MAX_HITS; ++count2)
			{
				double t = ts[count2];
				if( t >= 0 && t <= 1 )
				{
					DOUBLE2 diff = (2 * (q2 - q1) + 2 * (q0 - q1)) * t + 2 * (q1 - q0);
					DOUBLE2 ortho = diff.Orthogonal();
					if( (ortho.DotProduct(v) * sense < 0) || sense == 0)
					{
						DOUBLE2 h = Lerp( Lerp(q0, q1, t), Lerp(q1, q2, t), t);
						double time = h.DotProduct(v) / vDv;
						//time >= -maxLambda
						if( time >= 0 && time < maxLambda )
						{
							HIT hit;
							hit.point = p+h;
							hit.lambda = time;
							hit.normal = ortho.Normalized();
							m_HitArr[hitCount++] = hit;
						}
					}
				}
			}
		}
	}

	std::sort(m_HitArr, m_HitArr+hitCount, sortHitOnTime);

	hitCount =std::min(hitCount, hitArrSize);
	for(int count = 0; count < hitCount; ++count )
	{
		hitArr[count]=m_HitArr[count];
	}
	return hitCount;
}

int HitOutline::SolveQuadratic(double a, double b, double c, double* xArr)
{
	int numberOfXs = 0;

	double epsilon = 1e-6;

	if( fabs(a) < epsilon )
	{
		xArr[0] = xArr[1] = SolveLinear(b, c);
		numberOfXs = 1;
	}
	else
	{
		// Compute the discriminant d
		double d = b * b - 4 * a * c;

		if( d < 0 )
		{
			// No real solutions
			xArr[0] = xArr[1] = DBL_NAN;
			numberOfXs = 0;
		}
		else if( fabs(d) < epsilon )
		{
			// One real solution
			xArr[0] = xArr[1] = -b / (2 * a);
			numberOfXs = 1;
		}
		else
		{
			// Two real solutions
			xArr[0] = (-b + sqrt(d)) / (2 * a);
			xArr[1] = (-b - sqrt(d)) / (2 * a);
			numberOfXs = 2;
		}
	}

	return numberOfXs;
}

double HitOutline::SolveLinear(double a, double b) 
{
	return -b / a;
}

//-----------------------------------------------------------------
// HitRegion Object
// http://www.digitalartsandentertainment.be/
//-----------------------------------------------------------------
HitRegion::HitRegion() :
	m_D2DFactoryPtr(GameEngine::GetSingleton()->GetD2DFactory()),
	m_GeometryPtr(nullptr), m_TransformedGeometryPtr(nullptr),
	m_HitOutlinePtr(nullptr)
{

}

HitRegion::HitRegion(RECT r) :
	m_D2DFactoryPtr(GameEngine::GetSingleton()->GetD2DFactory()),
	m_GeometryPtr(nullptr), m_TransformedGeometryPtr(nullptr),
	m_HitOutlinePtr(nullptr)
{
	CreateFromRect(r.left, r.top, r.right, r.bottom);
}

HitRegion::HitRegion(double centerX, double centerY, double radiusX, double radiusY) :
	m_D2DFactoryPtr(GameEngine::GetSingleton()->GetD2DFactory()),
	m_GeometryPtr(nullptr), m_TransformedGeometryPtr(nullptr),
	m_HitOutlinePtr(nullptr)
{
	CreateFromEllipse(centerX, centerY, radiusX, radiusY);
}

HitRegion::HitRegion(const std::vector<DOUBLE2>& pntArr, bool close) :
	m_D2DFactoryPtr(GameEngine::GetSingleton()->GetD2DFactory()),
	m_GeometryPtr(nullptr), m_TransformedGeometryPtr(nullptr),
	m_HitOutlinePtr(nullptr)
{
	CreateFromPolygon(pntArr, close);
}

HitRegion::HitRegion(const String& filePathRef) :
	m_D2DFactoryPtr(GameEngine::GetSingleton()->GetD2DFactory()),
	m_GeometryPtr(nullptr), m_TransformedGeometryPtr(nullptr),
	m_HitOutlinePtr(nullptr)
{
	CreateFromSVG(filePathRef);
}

HitRegion::~HitRegion()
{
	if (m_GeometryPtr != nullptr) m_GeometryPtr->Release();
	if (m_TransformedGeometryPtr != nullptr) m_TransformedGeometryPtr->Release();
	if (m_HitOutlinePtr != nullptr) delete m_HitOutlinePtr;
}

bool HitRegion::CreateFromRect(double left, double top, double right, double bottom)
{
	ID2D1RectangleGeometry* rgPtr = nullptr;
	m_HResult = m_D2DFactoryPtr->CreateRectangleGeometry(D2D1::RectF((FLOAT) left, (FLOAT) top, (FLOAT) (right), (FLOAT) (bottom)), &rgPtr);

	if(SUCCEEDED(m_HResult))
	{
		//ID2D1EllipseGeometry inherits from interface ID2D1Geometry
		if (m_GeometryPtr != nullptr) m_GeometryPtr->Release();
		m_GeometryPtr = rgPtr;
		CreateTransformedGeometry();
		Simplify();//prepare for raycast
		return true;
	}
	else 
	{
		GameEngine::GetSingleton()->MessageBox(String("HitRegion CreateRect Failed"));
		exit(-1);
	}
	return false;
}

bool HitRegion::CreateFromEllipse(double centerX, double centerY, double radiusX, double radiusY)
{
	ID2D1EllipseGeometry* eg = nullptr;
	m_HResult = m_D2DFactoryPtr->CreateEllipseGeometry(D2D1::Ellipse(D2D1::Point2F((FLOAT) centerX, (FLOAT) centerY), (FLOAT) radiusX, (FLOAT) radiusY), &eg);
	if(SUCCEEDED(m_HResult))
	{
		//ID2D1EllipseGeometry inherits from interface ID2D1Geometry
		if (m_GeometryPtr != nullptr) m_GeometryPtr->Release();
		m_GeometryPtr = eg;
		CreateTransformedGeometry();
		Simplify();//prepare for raycast
		return true;
	}
	else 
	{
		GameEngine::GetSingleton()->MessageBox(String("HitRegion CreateEllipse Failed"));
		exit(-1);
	}
	return false;
}

bool HitRegion::CreateFromPolygon(const std::vector<DOUBLE2>& pntArr, bool close)
{
	ID2D1GeometrySink* sinkPtr = nullptr;
	ID2D1PathGeometry* pathGeometryPtr = nullptr;

	HRESULT hr = S_FALSE;
	if (pntArr.size() > 0) hr = S_OK;
	if (SUCCEEDED(hr))
	{
		hr = m_D2DFactoryPtr->CreatePathGeometry(&pathGeometryPtr);
	}
	if (SUCCEEDED(hr))
	{
		// Write to the path geometry using the geometry sink.
		hr = pathGeometryPtr->Open(&sinkPtr);

		if (SUCCEEDED(hr))
		{
			sinkPtr->BeginFigure(D2D1::Point2F((FLOAT) pntArr[0].x, (FLOAT) pntArr[0].y), D2D1_FIGURE_BEGIN_FILLED);
			for (unsigned int count = 1; count < pntArr.size(); ++count)
			{
				sinkPtr->AddLine(D2D1::Point2F((FLOAT) pntArr[count].x, (FLOAT) pntArr[count].y));
			}

			if (close) sinkPtr->EndFigure(D2D1_FIGURE_END_CLOSED);
			else sinkPtr->EndFigure(D2D1_FIGURE_END_OPEN);

			hr = sinkPtr->Close();
		}
		if (sinkPtr != nullptr) sinkPtr->Release();
	}
	if (SUCCEEDED(hr))
	{
		if (m_GeometryPtr != nullptr) m_GeometryPtr->Release();
		m_GeometryPtr = pathGeometryPtr;
		CreateTransformedGeometry();
		Simplify();//prepare for raycast
		return true;
	}
	else 
	{
		GameEngine::GetSingleton()->MessageBox(String("HitRegion CreatePolygon Failed"));
		exit(-1);
	}
}

bool HitRegion::CreateFromSVG(const String& filePathRef)
{
	SVGLoader sVGLoader;
	ID2D1Geometry* geometryPtr = nullptr;
	bool result = sVGLoader.LoadGeometryFromSvgFile(filePathRef, geometryPtr);

	if (m_GeometryPtr != nullptr) 
	{
		m_GeometryPtr->Release();
		m_GeometryPtr = nullptr;
	}
	m_GeometryPtr = geometryPtr;
	CreateTransformedGeometry();
	Simplify();//prepare for raycast
	return result;
}

bool HitRegion::HitTest(HitRegion* regPtr) const
{
	HRESULT hr;
	CheckIfCreated(regPtr->GetTransformedGeometry());
	CheckIfCreated(m_TransformedGeometryPtr);

	D2D1_GEOMETRY_RELATION result = D2D1_GEOMETRY_RELATION_UNKNOWN;
	hr = m_TransformedGeometryPtr->CompareWithGeometry(regPtr->GetTransformedGeometry(), D2D1::IdentityMatrix(), &result);
	if (SUCCEEDED(hr))
	{
		if (result != D2D1_GEOMETRY_RELATION_DISJOINT) return true;
	}
	return false;
}

bool HitRegion::HitTest(double x, double y) const
{
	CheckIfCreated(m_TransformedGeometryPtr);

	BOOL bHit;
	m_TransformedGeometryPtr->FillContainsPoint(D2D1::Point2F((FLOAT) x, (FLOAT) y), D2D1::Matrix3x2F::Identity(), &bHit);
	if (bHit) return true;
	else return false;
}

bool HitRegion::HitTest(DOUBLE2 pt) const
{
	return HitTest(pt.x, pt.y);
}

RECT2 HitRegion::CollisionTest(HitRegion* regPtr) const
{
	HRESULT hr = 0;
	CheckIfCreated(regPtr->GetTransformedGeometry());
	CheckIfCreated(m_TransformedGeometryPtr);

	D2D1_RECT_F bounds = D2D1::RectF();

	//if there is no intersection, there is no need to calculate the intersection HitRegion -> So return an empty rect

	//this "optimisation" doubles the CollisionTest execution time
	//RECT nulrect={};
	//if(!HitTest(regPtr))return nulrect;

	ID2D1PathGeometry* pathGeometryIntersectPtr = nullptr;
	ID2D1GeometrySink* geometrySinkPtr = nullptr;
	hr = m_D2DFactoryPtr->CreatePathGeometry(&pathGeometryIntersectPtr);
	hr = pathGeometryIntersectPtr->Open(&geometrySinkPtr);
	if (SUCCEEDED(hr))
	{
		hr = m_TransformedGeometryPtr->CombineWithGeometry(regPtr->GetTransformedGeometry(), D2D1_COMBINE_MODE_INTERSECT, NULL, 0.0f, geometrySinkPtr);
	}
	else
	{
		DebugBreak();
	}

	if (SUCCEEDED(hr))
	{
		hr = geometrySinkPtr->Close();
	}
	else
	{
		DebugBreak();
	}

	geometrySinkPtr->Release();

	if (SUCCEEDED(hr))
	{
		hr = pathGeometryIntersectPtr->GetBounds(D2D1::IdentityMatrix(), &bounds);
		// If the bounds are empty, this will be a rect where bounds.left > bounds.right.
		if(bounds.left > bounds.right) bounds = D2D1::RectF();
	}
	else
	{
		DebugBreak();
	}
	pathGeometryIntersectPtr->Release();

	//return boundingbox;
	RECT2 rect(bounds.left, bounds.top, bounds.right, bounds.bottom);
	return rect;
}

RECT2 HitRegion::CollisionTest(RECT2 rect)
{
	
	HIT hitArr[44]={};			// contains all the intersectionpoints
	int intersectionSum = 0;	// total number of intersection points
	//upper horizontal line segment
	int numIntersections = Raycast(DOUBLE2(rect.left, rect.top), DOUBLE2(rect.right-rect.left, 0), hitArr, 10, IntersectionMode::INOUT);	
	intersectionSum += numIntersections;
	//lower horizontal line segment
	 numIntersections = Raycast(DOUBLE2(rect.left, rect.bottom), DOUBLE2(rect.right-rect.left, 0), &hitArr[intersectionSum], 10, IntersectionMode::INOUT);	
	intersectionSum += numIntersections;
	//left vertical line segment
	 numIntersections = Raycast(DOUBLE2(rect.left, rect.top), DOUBLE2(0, rect.bottom-rect.top), &hitArr[intersectionSum], 10, IntersectionMode::INOUT);	
	intersectionSum += numIntersections;
	//right vertical line segment
	 numIntersections = Raycast(DOUBLE2(rect.right, rect.top), DOUBLE2(0, rect.bottom-rect.top), &hitArr[intersectionSum], 10, IntersectionMode::INOUT);	
	intersectionSum += numIntersections;

	//for performance: if no intersection points, do not check whether the corners are inside the hitregion or not
	// on the other hand, always checking these corners enables the search for a intersectionrect even if the rect is completely inside the region.
	//if(intersectionSum>0) 
	//{
		RECT2 regionBounds = GetBounds();
		double rightedge = std::max(rect.right+1, regionBounds.right+1);
		HIT hitArrCorners[10]={};
		//check all 4 corner points of the rect, add them if they are inside the region
		numIntersections = Raycast(DOUBLE2(rect.left, rect.top), DOUBLE2(rightedge, 0), hitArrCorners, 10, IntersectionMode::INOUT);	
		//an uneven number of intersections means the point is inside the region
		if(numIntersections%2)
		{
			hitArr[intersectionSum].point = DOUBLE2(rect.left, rect.top);
			++intersectionSum;
		}

		numIntersections = Raycast(DOUBLE2(rect.right, rect.top), DOUBLE2(rightedge, 0), hitArrCorners, 10, IntersectionMode::INOUT);	
		//an uneven number of intersections means the point is inside the region
		if(numIntersections%2)
		{
			hitArr[intersectionSum].point = DOUBLE2(rect.right, rect.top);
			++intersectionSum;
		}

		numIntersections = Raycast(DOUBLE2(rect.left, rect.bottom), DOUBLE2(rightedge, 0), hitArrCorners, 10, IntersectionMode::INOUT);	
		//an uneven number of intersections means the point is inside the region
		if(numIntersections%2)
		{
			hitArr[intersectionSum].point = DOUBLE2(rect.left, rect.bottom);
			++intersectionSum;
		}

		numIntersections = Raycast(DOUBLE2(rect.right, rect.bottom), DOUBLE2(rightedge, 0), hitArrCorners, 10, IntersectionMode::INOUT);	
		//an uneven number of intersections means the point is inside the region
		if(numIntersections%2)
		{
			hitArr[intersectionSum].point = DOUBLE2(rect.right, rect.bottom);
			++intersectionSum;
		}
	//}

	//determine bounding rect
	double left = hitArr[0].point.x;
	double right = hitArr[0].point.x;
	double top = hitArr[0].point.y;
	double bottom = hitArr[0].point.y;

	for ( int index = 0; index < intersectionSum; index++)
	{
		if(hitArr[index].point.x < left) left = hitArr[index].point.x;
		if(hitArr[index].point.x > right) right = hitArr[index].point.x;
		if(hitArr[index].point.y < top) top = hitArr[index].point.y;
		if(hitArr[index].point.y > bottom) bottom = hitArr[index].point.y;
	}

	//return boundingbox;
	RECT2 boundingbox(left, top, right, bottom);
	return boundingbox;
}

RECT2 HitRegion::GetBounds() const
{
	HRESULT hr;
	CheckIfCreated(m_TransformedGeometryPtr);
	D2D1_RECT_F bounds=D2D1::RectF();

	hr = m_TransformedGeometryPtr->GetBounds(D2D1::IdentityMatrix(), &bounds);
	// If the bounds are empty, this will be a rect where bounds.left > bounds.right.
	if(bounds.left > bounds.right) bounds = D2D1::RectF();

	RECT2 rect;
	rect.left = bounds.left;
	rect.top = bounds.top;
	rect.right = bounds.right;
	rect.bottom = bounds.bottom;

	return rect;
}

int HitRegion::Raycast(DOUBLE2 startPoint, DOUBLE2 vector, HIT* hitArr, int hitArrSize, IntersectionMode intersectionMode)
{
	if(m_HitOutlinePtr == nullptr)
	{
		GameEngine::GetSingleton()->MessageBox(String("You must call Simplify before Raycast"));
	}	
	//Transform point and vector to object space
	DOUBLE2 localStartPoint = m_MatTransform.Inverse().TransformPoint(startPoint);
	DOUBLE2 localVector = m_MatTransform.Inverse().TransformVector(vector);
	//pass the Raycast to the HitOutline
	int sense = 0;
	switch (intersectionMode)
	{
	case HitRegion::IntersectionMode::INOUT:
		sense = 0;
		break;
	case HitRegion::IntersectionMode::INGOING:
		sense = -1;
		break;
	case HitRegion::IntersectionMode::OUTGOING:
		sense = 1;
		break;
	default:
		break;
	}

	int numHits = m_HitOutlinePtr->Raycast(localStartPoint, localVector, 1, hitArr, hitArrSize, sense);
	//transform the results to world space
	for(int count = 0; count < numHits; ++count)
	{
		hitArr[count].point = m_MatTransform.TransformPoint(hitArr[count].point);
		hitArr[count].normal = m_MatTransform.TransformVector(hitArr[count].normal);
		//fixed bug: normalize: length can change when scaling
		hitArr[count].normal = hitArr[count].normal.Normalized();
	}
	return numHits;
}

void HitRegion::SetPos(double x, double y)
{
	CheckIfCreated(m_GeometryPtr);

	MATRIX3X2 matTranslate = MATRIX3X2::CreateTranslationMatrix((FLOAT) x, (FLOAT) y);
	SetTransformMatrix(matTranslate);
}

void HitRegion::SetPos(DOUBLE2 pt)
{
	SetPos(pt.x, pt.y);
}

void HitRegion::Move(double dx, double dy)
{
	MATRIX3X2 matTranslate = MATRIX3X2::CreateTranslationMatrix((FLOAT) dx, (FLOAT) dy);
	SetTransformMatrix(m_MatTransform * matTranslate);
}    

ID2D1TransformedGeometry* HitRegion::GetTransformedGeometry() const
{ 
	return m_TransformedGeometryPtr; 
}

ID2D1Geometry* HitRegion::GetGeometry() const
{ 
	return m_GeometryPtr; 
}

void HitRegion::CheckIfCreated(ID2D1Geometry* collisionMeshPtr) const
{
	if (collisionMeshPtr == nullptr)
		GameEngine::GetSingleton()->MessageBox(String("HitRegion object is being used but no Create() function has been called!"));
}

void HitRegion::SetTransformMatrix(MATRIX3X2 matTrans)
{
	CheckIfCreated(m_GeometryPtr);

	m_MatTransform = matTrans;

	if(m_TransformedGeometryPtr != nullptr) m_TransformedGeometryPtr->Release();
	D2D1_MATRIX_3X2_F d2dTransform = m_MatTransform.ToMatrix3x2F();
	m_D2DFactoryPtr->CreateTransformedGeometry(m_GeometryPtr, &d2dTransform, &m_TransformedGeometryPtr);
}

MATRIX3X2 HitRegion::GetTransformMatrix() const
{ 
	return m_MatTransform; 
}

HitRegion* HitRegion::ExcludeMesh(HitRegion* excludingMeshPtr) const
{
	return Combine(excludingMeshPtr, HitRegion::CombineMode::Exclude);
}

HitRegion* HitRegion::UnionMesh(HitRegion* includingMeshPtr) const
{
	return Combine(includingMeshPtr, HitRegion::CombineMode::Union);
}

HitRegion* HitRegion::InterSectMesh(HitRegion* interSectingMeshPtr) const
{
	return Combine(interSectingMeshPtr, HitRegion::CombineMode::Intersect);
}

HitRegion* HitRegion::XORMesh(HitRegion* meshPtr) const
{
	return Combine(meshPtr, HitRegion::CombineMode::XOr);
}

HitRegion* HitRegion::Combine(HitRegion* meshPtr, CombineMode mode) const
{
	//todo: do not use the transformed geometries
	HRESULT hr = 0;

	CheckIfCreated(meshPtr->GetTransformedGeometry());
	CheckIfCreated(m_GeometryPtr); 

	D2D1_COMBINE_MODE combineMode = D2D1_COMBINE_MODE_EXCLUDE;
	if (mode == HitRegion::CombineMode::Union) combineMode = D2D1_COMBINE_MODE_UNION;
	if (mode == HitRegion::CombineMode::Intersect) combineMode = D2D1_COMBINE_MODE_INTERSECT;
	if (mode == HitRegion::CombineMode::XOr) combineMode = D2D1_COMBINE_MODE_XOR;

	ID2D1PathGeometry* pathGeometryIntersectPtr = nullptr;
	ID2D1GeometrySink* geometrySinkPtr = nullptr;
	hr = m_D2DFactoryPtr->CreatePathGeometry(&pathGeometryIntersectPtr);
	hr = pathGeometryIntersectPtr->Open(&geometrySinkPtr);
	if (SUCCEEDED(hr))
	{
		hr = m_GeometryPtr->CombineWithGeometry(meshPtr->GetTransformedGeometry(), combineMode, NULL, 0.0f, geometrySinkPtr);
	}
	else
	{
		DebugBreak();
	}

	if (SUCCEEDED(hr))
	{
		hr = geometrySinkPtr->Close();
	}
	else
	{
		DebugBreak();
	}

	geometrySinkPtr->Release();

	if (SUCCEEDED(hr))
	{
		HitRegion* hitRegionPtr = new HitRegion();
		hitRegionPtr->m_GeometryPtr = pathGeometryIntersectPtr;
		hitRegionPtr->CreateTransformedGeometry();
		return hitRegionPtr;
	}
	else
	{
		GameEngine::GetSingleton()->MessageBox(String("Excluding Failed"));
	}

	return 0;
}

void HitRegion::CreateTransformedGeometry()
{
	SetTransformMatrix(m_MatTransform);
}

void HitRegion::Simplify(int maxDegree, double flatteningTolerance)
{
	HitOutline* newHitOutlinePtr = nullptr;
	ID2D1GeometrySink * sinkPtr = nullptr;
	ID2D1PathGeometry * pathGeometryPtr;
	HRESULT hr = GameEngine::GetSingleton()->GetD2DFactory()->CreatePathGeometry(&pathGeometryPtr);

	if (SUCCEEDED(hr))
	{
		// Write to the path geometry using the geometry sink.
		hr = pathGeometryPtr->Open(&sinkPtr);

		if (SUCCEEDED(hr))
		{
			newHitOutlinePtr = new HitOutline(m_GeometryPtr, sinkPtr, maxDegree, flatteningTolerance);
			hr = sinkPtr->Close();
		}
		sinkPtr->Release();
	}
	if( FAILED(hr) )
	{
		GameEngine::GetSingleton()->MessageBox(String("Geometry::Simplify failed"));
	}
	m_GeometryPtr->Release();
	m_GeometryPtr = pathGeometryPtr;

	SetTransformMatrix(m_MatTransform);
	delete m_HitOutlinePtr;
	m_HitOutlinePtr = newHitOutlinePtr;
}

//-----------------------------------------------------------------
// COLOR Constructors
//-----------------------------------------------------------------
COLOR::COLOR() : red(255), green(255), blue(255), alpha(255)
{}
COLOR::COLOR(unsigned char redVal, unsigned char greenVal, unsigned char blueVal, unsigned char alphaVal) : red(redVal), green(greenVal), blue(blueVal), alpha(alphaVal)
{}
//-----------------------------------------------------------------
// RECT2 Constructors
//-----------------------------------------------------------------
RECT2::RECT2() : left(0), top(0), right(0), bottom(0)
{}

RECT2::RECT2(double leftVal, double topVal, double rightVal, double bottomVal) : left(leftVal), top(topVal), right(rightVal), bottom(bottomVal)
{}


//-----------------------------------------------------------------
// DOUBLE2 Constructors, friend operators, operators, general methods
//-----------------------------------------------------------------
DOUBLE2::DOUBLE2() : x(0), y(0)
{}

DOUBLE2::DOUBLE2(double x, double y) : x(x), y(y)
{}

DOUBLE2::DOUBLE2(const D2D1_POINT_2F& d2dPoint) : x(d2dPoint.x), y(d2dPoint.y)
{}

DOUBLE2 operator*(double factor, const DOUBLE2& rightRef)
{
	return DOUBLE2(rightRef.x * factor, rightRef.y * factor);
}

std::ostream& operator<<(std::ostream& os, DOUBLE2 right)
{
	os << "DOUBLE2( " << right.x << ", " << right.y << " )";
	return os;
}

std::wostream& operator<<(std::wostream& wos, DOUBLE2 right)
{
	wos << L"DOUBLE2( " << right.x << L", " << right.y << L" )";
	return wos;
}

DOUBLE2 Lerp(const DOUBLE2& fromRef, const DOUBLE2& toRef, double lambda)
{
	return fromRef + (toRef - fromRef) * lambda;
}

DOUBLE2& DOUBLE2::operator=(const DOUBLE2& otherRef)
{
	if (&otherRef != this)			// check for self assignment
	{
		x = otherRef.x;
		y = otherRef.y;
	}

	return *this;
}

DOUBLE2& DOUBLE2::operator=(const D2D1_POINT_2F& otherRef)
{
	x = otherRef.x;
	y = otherRef.y;

	return *this;
}

DOUBLE2 DOUBLE2::operator+(const DOUBLE2& otherRef) const
{
	return DOUBLE2(x + otherRef.x, y + otherRef.y);
}

DOUBLE2 DOUBLE2::operator-(const DOUBLE2& otherRef) const
{
	return DOUBLE2(x - otherRef.x, y - otherRef.y);
}

DOUBLE2 DOUBLE2::operator-() const
{
	return DOUBLE2(-x, -y);
}

DOUBLE2 DOUBLE2::operator+() const
{
	return *this;
}

DOUBLE2 DOUBLE2::operator*(double factor) const
{
	return DOUBLE2(x * factor, y * factor);
}

DOUBLE2 DOUBLE2::operator/(double divisor) const
{
	return DOUBLE2(x / divisor, y / divisor);
}

DOUBLE2& DOUBLE2::operator+=(const DOUBLE2& otherRef)
{
	x += otherRef.x;
	y += otherRef.y;

	return *this;
}

DOUBLE2& DOUBLE2::operator-=(const DOUBLE2& otherRef)
{
	x -= otherRef.x;
	y -= otherRef.y;

	return *this;
}

DOUBLE2& DOUBLE2::operator*=(double factor)
{
	x *= factor;
	y *= factor;

	return *this;
}

DOUBLE2& DOUBLE2::operator/=(double divisor)
{
	x /= divisor;
	y /= divisor;

	return *this;
}

bool DOUBLE2::operator==(const DOUBLE2& otherRef) const
{
	return x == otherRef.x && y == otherRef.y;
}

bool DOUBLE2::operator!=(const DOUBLE2& otherRef) const
{
	return !(*this == otherRef);
}

bool DOUBLE2::Equals(const DOUBLE2& otherRef, double epsilon) const
{
	return abs(x - otherRef.x) < epsilon && abs(y - otherRef.y) < epsilon;
}

D2D1_POINT_2F DOUBLE2::ToPoint2F() const
{
	D2D1_POINT_2F p;
	p.x = (FLOAT)x;
	p.y = FLOAT(y);
	return p;
}

double DOUBLE2::DotProduct(const DOUBLE2& otherRef) const
{
	return x * otherRef.x + y * otherRef.y;
}

double DOUBLE2::Determinant(const DOUBLE2& otherRef) const
{
	return x * otherRef.y - y * otherRef.x;
}

String DOUBLE2::ToString() const
{
	return String("[") + String(x) + String(", ") + String(y) + String("]");
}

double DOUBLE2::Norm() const
{
	return Length();
}

double DOUBLE2::Length() const
{
	return sqrt(x * x + y * y);
}

double DOUBLE2::AngleWith(const DOUBLE2& otherRef) const
{
	double angleA = atan2(y, x);
	double angleB = atan2(otherRef.y, otherRef.x);
	return angleB - angleA;
}

DOUBLE2 DOUBLE2::Normalized(double epsilon) const
{
	double length = Length();
	if (length < epsilon) return DOUBLE2(0, 0);
	else return DOUBLE2(x / length, y / length);
}

DOUBLE2 DOUBLE2::Orthogonal() const
{
	return DOUBLE2(-y, x);
}


//------------------------------------------------------------------------------
// MATRIX3X2 Constructors, friend operators, operators, methods, static methods
//------------------------------------------------------------------------------
MATRIX3X2::MATRIX3X2(DOUBLE2 dirX, DOUBLE2 dirY, DOUBLE2 orig) : dirX(dirX), dirY(dirY), orig(orig)
{}

MATRIX3X2::MATRIX3X2(double e1X, double e1Y, double e2X, double e2Y, double oX, double oY) : dirX(e1X, e1Y), dirY(e2X, e2Y), orig(oX, oY)
{}

MATRIX3X2::MATRIX3X2(const MATRIX3X2& sourceRef) : dirX(sourceRef.dirX), dirY(sourceRef.dirY), orig(sourceRef.orig)
{}

MATRIX3X2::MATRIX3X2(const Matrix3x2F& mat) : dirX(mat._11, mat._12), dirY(mat._21, mat._22), orig(mat._31, mat._32)
{}

MATRIX3X2 operator*(const MATRIX3X2& matrix1, const MATRIX3X2& matrix2)
{
	return MATRIX3X2(DOUBLE2(matrix1.dirX.x * matrix2.dirX.x + matrix1.dirX.y * matrix2.dirY.x, matrix1.dirX.x * matrix2.dirX.y + matrix1.dirX.y * matrix2.dirY.y),
		DOUBLE2(matrix1.dirY.x * matrix2.dirX.x + matrix1.dirY.y * matrix2.dirY.x, matrix1.dirY.x * matrix2.dirX.y + matrix1.dirY.y * matrix2.dirY.y),
		DOUBLE2(matrix1.orig.x * matrix2.dirX.x + matrix1.orig.y * matrix2.dirY.x + matrix2.orig.x, matrix1.orig.x * matrix2.dirX.y + matrix1.orig.y * matrix2.dirY.y + matrix2.orig.y));
}

std::ostream& operator<<(std::ostream& os, MATRIX3X2 matrix)
{
	os << "MATRIX3X2( " << matrix.dirX.x << ", " << matrix.dirX.y << ", " << matrix.dirY.x << ", " << matrix.dirY.y << ", " << matrix.orig.x << ", " << matrix.orig.y << " )";

	return os;
}

std::wostream& operator<<(std::wostream& wos, const MATRIX3X2& matrix)
{
	wos << L"MATRIX3X2( " << matrix.dirX.x << L", " << matrix.dirX.y << L", " << matrix.dirY.x << L", " << matrix.dirY.y << L", " << matrix.orig.x << L", " << matrix.orig.y << L" )";

	return wos;
}

DOUBLE2 MATRIX3X2::TransformVector(DOUBLE2 vector) const
{
	return vector.x * dirX + vector.y * dirY;
}

DOUBLE2 MATRIX3X2::TransformPoint(DOUBLE2 point) const
{
	return orig + TransformVector(point - DOUBLE2(0, 0));
}

double MATRIX3X2::Determinant() const
{
	return dirX.x * dirY.y - dirX.y * dirY.x;
}

MATRIX3X2 MATRIX3X2::Inverse() const
{
	//calculate derminant
	double det = Determinant();
	//1)calculate matrix ofstd::minors
	//2)Use the alternating law of signs to produce the matrix of cofactors 
	//3)Transpose
	//4)the inverse matrix is 1/Determinant * the resulting matrix
	return MATRIX3X2(DOUBLE2(+dirY.y, -dirX.y) / det,
		DOUBLE2(-dirY.x, +dirX.x) / det,
		DOUBLE2(dirY.x * orig.y - dirY.y * orig.x, -(dirX.x * orig.y - dirX.y * orig.x)) / det);
}

bool MATRIX3X2::Equals(MATRIX3X2 p, double) const
{
	return dirX.Equals(p.dirX) && dirY.Equals(p.dirY) && orig.Equals(p.orig);
}

bool MATRIX3X2::operator==(const MATRIX3X2& other) const
{
	return dirX == other.dirX && dirY == other.dirY && orig == other.orig;
}

bool MATRIX3X2::operator!=(const MATRIX3X2& other) const
{
	return !(*this == other);
}

Matrix3x2F MATRIX3X2::ToMatrix3x2F() const
{
	Matrix3x2F mat;

	mat._11 = (FLOAT)dirX.x;
	mat._12 = (FLOAT)dirX.y;
	mat._21 = (FLOAT)dirY.x;
	mat._22 = (FLOAT)dirY.y;
	mat._31 = (FLOAT)orig.x;
	mat._32 = (FLOAT)orig.y;

	return mat;
}

String MATRIX3X2::ToString() const
{
	return String("x = ") + dirX.ToString() + String("\ny = ") + dirY.ToString() + String("\no = ") + orig.ToString();
}

void MATRIX3X2::SetAsIdentity()
{
	dirX = DOUBLE2(1, 0);
	dirY = DOUBLE2(0, 1);
	orig = DOUBLE2(0, 0);
}

void MATRIX3X2::SetAsRotate(double radians)
{
	dirX = DOUBLE2(cos(radians), sin(radians));
	dirY = DOUBLE2(-sin(radians), cos(radians));
	orig = DOUBLE2(0, 0);
}
void MATRIX3X2::SetAsTranslate(double tx, double ty)
{
	dirX = DOUBLE2(1, 0);
	dirY = DOUBLE2(0, 1);
	orig = DOUBLE2(tx, ty);
}

void MATRIX3X2::SetAsTranslate(DOUBLE2 pt)
{
	dirX = DOUBLE2(1, 0);
	dirY = DOUBLE2(0, 1);
	orig = DOUBLE2(pt.x, pt.y);
}

void MATRIX3X2::SetAsScale(double scaleX, double scaleY)
{
	dirX = DOUBLE2(scaleX, 0);
	dirY = DOUBLE2(0, scaleY);
	orig = DOUBLE2(0, 0);
}

void MATRIX3X2::SetAsScale(double scale)
{
	SetAsScale(scale, scale);
}

MATRIX3X2 MATRIX3X2::CreateRotationMatrix(double angle)
{
	return MATRIX3X2(DOUBLE2(cos(angle), sin(angle)), DOUBLE2(-sin(angle), cos(angle)), DOUBLE2());
}

MATRIX3X2 MATRIX3X2::CreateIdentityMatrix()
{
	return MATRIX3X2(DOUBLE2(1, 0), DOUBLE2(0, 1), DOUBLE2());
}

MATRIX3X2 MATRIX3X2::CreateScalingMatrix(double scale)
{
	return CreateScalingMatrix(scale, scale);
}

MATRIX3X2 MATRIX3X2::CreateScalingMatrix(DOUBLE2 scaleXY)
{
	return CreateScalingMatrix(scaleXY.x, scaleXY.y);
}

MATRIX3X2 MATRIX3X2::CreateScalingMatrix(double scaleX, double scaleY)
{
	return MATRIX3X2(DOUBLE2(scaleX, 0), DOUBLE2(0, scaleY), DOUBLE2());
}

MATRIX3X2 MATRIX3X2::CreateTranslationMatrix(DOUBLE2 origin)
{
	return MATRIX3X2(DOUBLE2(1, 0), DOUBLE2(0, 1), origin);
}

MATRIX3X2 MATRIX3X2::CreateTranslationMatrix(double tx, double ty)
{
	return CreateTranslationMatrix(DOUBLE2(tx, ty));
}

//-----------------------------------------------------------------
// Audio methods
//-----------------------------------------------------------------
// set static datamember to zero
int Audio::m_Nr = 0;

#pragma warning(disable:4311)
Audio::Audio(const String& name) : m_Playing(false), m_Paused(false), m_MustRepeat(false), m_hWnd(0), m_Volume(100), m_CommandQueue(new std::queue<String>)
{
	if (name.Rfind(String(".mp3")) || name.Rfind(String(".wav")) || name.Rfind(String(".mid")))
	{
		m_Alias = String("audio") + String(m_Nr++);
		m_FileName = name;

		Create(name);
	}
}

Audio::Audio(int IDAudio, const String& type) : m_Playing(false), m_Paused(false), m_MustRepeat(false), m_hWnd(0), m_Volume(100), m_CommandQueue(new std::queue<String>)
{
	if (type == String("MP3") || type == String("WAV") || type == String("MID"))
	{
		m_Alias = String("audio") + String(m_Nr++);
		m_FileName = String("temp\\") + m_Alias;

		if (type == String("MP3")) m_FileName += String(".mp3");
		else if (type == String("WAV")) m_FileName += String(".wav");
		else m_FileName += String(".mid");

		Extract((WORD)IDAudio, type, m_FileName);

		Create(m_FileName);
	}
}

void Audio::Create(const String& name)
{
	TCHAR buffer[100];

	String sendString;

	if (name.Rfind(String(".mp3"))) sendString = String("open \"") + m_FileName + "\" type mpegvideo alias " + m_Alias;
	else if (name.Rfind(String(".wav"))) sendString = String("open \"") + m_FileName + "\" type waveaudio alias " + m_Alias;
	else if (name.Rfind(String(".mid"))) sendString = String("open \"") + m_FileName + "\" type sequencer alias " + m_Alias;

	int result = mciSendString(sendString.C_str(), 0, 0, 0);
	if (result != 0) return;

	sendString = String("set ") + String(m_Alias) + " time format milliseconds";
	mciSendString(sendString.C_str(), 0, 0, 0);

	sendString = String("status ") + String(m_Alias) + " length";
	mciSendString(sendString.C_str(), buffer, 100, 0);

	m_Duration = String(buffer).ToInteger();

	// Create a window to catch the MM_MCINOTIFY message with
	m_hWnd = CreateWindow(TEXT("STATIC"), TEXT(""), 0, 0, 0, 0, 0, 0, 0, GameEngine::GetSingleton()->GetInstance(), 0);
	SetWindowLongPtr(m_hWnd, GWLP_WNDPROC, reinterpret_cast<LONG_PTR>(AudioProcStatic));	// set the custom message loop (subclassing)
	SetWindowLongPtr(m_hWnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(this));			// set this object as the parameter for the Proc
}

void Audio::Extract(WORD id, const String& sType, const String& sFilename)
{
	CreateDirectory(TEXT("temp\\"), NULL);

	HRSRC hrsrc = FindResource(NULL, MAKEINTRESOURCE(id), sType.C_str());
	HGLOBAL hLoaded = LoadResource(NULL, hrsrc);
	LPVOID lpLock = LockResource(hLoaded);
	DWORD dwSize = SizeofResource(NULL, hrsrc);
	HANDLE hFile = CreateFile(sFilename.C_str(), GENERIC_WRITE, 0, NULL, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
	DWORD dwByteWritten;
	WriteFile(hFile, lpLock, dwSize, &dwByteWritten, NULL);
	CloseHandle(hFile);
	FreeResource(hLoaded);
}

#pragma warning(default:4311)

Audio::~Audio()
{
	Stop();

	String sendString = String("close ") + m_Alias;
	mciSendString(sendString.C_str(), 0, 0, 0);

	// release the window resources if necessary
	if (m_hWnd)
	{
		DestroyWindow(m_hWnd);
		m_hWnd = 0;
	}
	delete m_CommandQueue;
}

void Audio::Play(int msecStart, int msecStop)
{
	if (!m_Playing)
	{
		m_Playing = true;
		m_Paused = false;

		if (msecStop == -1) QueuePlayCommand(msecStart);
		else QueuePlayCommand(msecStart, msecStop);
	}
	else if (m_Paused)
	{
		m_Paused = false;

		QueueResumeCommand();
	}
}

void Audio::Pause()
{
	if (m_Playing && !m_Paused)
	{
		m_Paused = true;

		QueuePauseCommand();
	}
}

void Audio::Stop()
{
	if (m_Playing)
	{
		m_Playing = false;
		m_Paused = false;

		QueueStopCommand();
	}
}

void Audio::QueuePlayCommand(int msecStart)
{
	QueueCommand(String("play ") + String(m_Alias) + " from " + String(msecStart) + " notify");
}

void Audio::QueuePlayCommand(int msecStart, int msecStop)
{
	QueueCommand(String("play ") + String(m_Alias) + " from " + String(msecStart) + " to " + String(msecStop) + " notify");
}

void Audio::QueuePauseCommand()
{
	QueueCommand(String("pause ") + String(m_Alias));
}

void Audio::QueueResumeCommand()
{
	QueueCommand(String("resume ") + String(m_Alias));
}

void Audio::QueueStopCommand()
{
	QueueCommand(String("stop ") + String(m_Alias));
}

void Audio::QueueVolumeCommand(int volume)
{
	QueueCommand(String("setaudio ") + String(m_Alias) + " volume to " + String(volume * 10));
}

void Audio::QueueCommand(const String& command)
{
	m_CommandQueue->push(command);
}

void Audio::Tick()
{
	if (!m_CommandQueue->empty())
	{
		SendMCICommand(m_CommandQueue->front());
		m_CommandQueue->pop();
	}
}

void Audio::SendMCICommand(const String& command) const
{
	int result = mciSendString(command.C_str(), 0, 0, m_hWnd);
}

const String& Audio::GetName() const
{
	return m_FileName;
}

const String& Audio::GetAlias() const
{
	return m_Alias;
}

bool Audio::IsPlaying() const
{
	return m_Playing;
}

bool Audio::IsPaused() const
{
	return m_Paused;
}

void Audio::SwitchPlayingOff()
{
	m_Playing = false;
	m_Paused = false;
}

void Audio::SetRepeat(bool repeat)
{
	m_MustRepeat = repeat;
}

bool Audio::GetRepeat() const
{
	return m_MustRepeat;
}

int Audio::GetDuration() const
{
	return m_Duration;
}

void Audio::SetVolume(int volume)
{
	m_Volume =std::min(100, std::max(0, volume));	// values below 0 and above 100 are trimmed to 0 and 100, respectively

	QueueVolumeCommand(volume);
}

int Audio::GetVolume() const
{
	return m_Volume;
}

bool Audio::Exists() const
{
	return m_hWnd ? true : false;
}

LRESULT Audio::AudioProcStatic(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
	Audio* audio = reinterpret_cast<Audio*>(GetWindowLongPtr(hWnd, GWLP_USERDATA));

	switch (msg)
	{
	case MM_MCINOTIFY: // message received when an audio file has finished playing - used for repeat function

		if (wParam == MCI_NOTIFY_SUCCESSFUL && audio->IsPlaying())
		{
			audio->SwitchPlayingOff();

			if (audio->GetRepeat()) audio->Play();	// repeat the audio
			//else audio->CallListeners();			// notify listeners that the audio file has come to an end
		}
	}
	return 0;
}


//------------------------------------------------------------------------------
// InputManager class definitions. Manages all input
//------------------------------------------------------------------------------

#if 0
// Static initializaton
PBYTE InputManager::m_pCurrKeyboardState = nullptr;
PBYTE InputManager::m_pOldKeyboardState = nullptr;
PBYTE InputManager::m_pKeyboardState0 = nullptr;
PBYTE InputManager::m_pKeyboardState1 = nullptr;
bool InputManager::m_KeyboardState0Active = true;
POINT InputManager::m_OldMousePosition = POINT();
POINT InputManager::m_CurrMousePosition = POINT();
POINT InputManager::m_MouseMovement = POINT();
bool InputManager::m_Enabled = true;
#endif

InputManager::InputManager(void)
{
	m_pCurrKeyboardState = nullptr;
	m_pOldKeyboardState = nullptr;
	m_pKeyboardState0 = nullptr;
	m_pKeyboardState1 = nullptr;
	m_KeyboardState0Active = true;
	m_OldMousePosition = POINT();
	m_CurrMousePosition = POINT();
	m_MouseMovement = POINT();
	m_Enabled = true;
}

InputManager::~InputManager(void)
{
	if (m_pKeyboardState0 != nullptr)
	{
		delete[] m_pKeyboardState0;
		delete[] m_pKeyboardState1;

		m_pKeyboardState0 = nullptr;
		m_pKeyboardState1 = nullptr;
		m_pCurrKeyboardState = nullptr;
		m_pOldKeyboardState = nullptr;
	}
}

void InputManager::SetEnabled(bool enabled)
{
	m_Enabled = enabled;
}

void InputManager::Initialize()
{
	if (m_pKeyboardState0 == nullptr)
	{
		m_pKeyboardState0 = new BYTE[256];
		m_pKeyboardState1 = new BYTE[256];

		GetKeyboardState(m_pKeyboardState0);
		GetKeyboardState(m_pKeyboardState1);
	}
}

bool InputManager::UpdateKeyboardStates()
{
	//Get Current KeyboardState and set Old KeyboardState
	BOOL getKeyboardResult;
	if (m_KeyboardState0Active)
	{
		getKeyboardResult = GetKeyboardState(m_pKeyboardState1);
		m_pOldKeyboardState = m_pKeyboardState0;
		m_pCurrKeyboardState = m_pKeyboardState1;
	}
	else
	{
		getKeyboardResult = GetKeyboardState(m_pKeyboardState0);
		m_pOldKeyboardState = m_pKeyboardState1;
		m_pCurrKeyboardState = m_pKeyboardState0;
	}

	m_KeyboardState0Active = !m_KeyboardState0Active;

	return getKeyboardResult>0 ? true : false;
}

void InputManager::Update()
{
	if (!m_Enabled)
		return;

	UpdateKeyboardStates();

	//Mouse Position
	m_OldMousePosition = m_CurrMousePosition;

	if (GetCursorPos(&m_CurrMousePosition))
	{
		ScreenToClient(GameEngine::GetSingleton()->GetWindow(), &m_CurrMousePosition);
	}

	m_MouseMovement.x = m_CurrMousePosition.x - m_OldMousePosition.x;
	m_MouseMovement.y = m_CurrMousePosition.y - m_OldMousePosition.y;
}

bool InputManager::IsKeyboardKeyDown(int key, bool previousFrame) const
{
	if (!m_pCurrKeyboardState || !m_pOldKeyboardState)
		return false;

	if (key > 0x07 && key <= 0xFE)
		return IsKeyboardKeyDown_unsafe(key, previousFrame);

	return false;
}

bool InputManager::IsMouseButtonDown(int button, bool previousFrame) const
{
	if (button > 0x00 && button <= 0x06)
		return IsMouseButtonDown_unsafe(button, previousFrame);

	return false;
}

bool InputManager::IsKeyboardKeyPressed(int key, bool previousFrame) const
{
	if (!m_pCurrKeyboardState || !m_pOldKeyboardState)
		return false;

	if (key > 0x07 && key <= 0xFE)
	{
		//previous frame not pressed, current frame pressed
		if (!IsKeyboardKeyDown_unsafe(key, true) && IsKeyboardKeyDown_unsafe(key))
		{
			return true;
		}
	}
	return false;
}

bool InputManager::IsMouseButtonPressed(int button, bool previousFrame) const
{
	if (button > 0x00 && button <= 0x06)
	{
		//previous frame not pressed, current frame pressed
		if (!IsMouseButtonDown_unsafe(button, true) && IsMouseButtonDown_unsafe(button))
		{
			return true;
		}
	}
	return false;
}

bool InputManager::IsKeyboardKeyReleased(int key, bool previousFrame) const
{
	if (!m_pCurrKeyboardState || !m_pOldKeyboardState)
		return false;

	if (key > 0x07 && key <= 0xFE)
	{
		//previous frame pressed, current frame not pressed
		if (IsKeyboardKeyDown_unsafe(key, true) && !IsKeyboardKeyDown_unsafe(key))
		{
			return true;
		}
	}
	return false;
}

bool InputManager::IsMouseButtonReleased(int button, bool previousFrame) const
{
	if (button > 0x00 && button <= 0x06)
	{
		//previous frame pressed, current frame not pressed
		if (IsMouseButtonDown_unsafe(button, true) && !IsMouseButtonDown_unsafe(button))
		{
			return true;
		}
	}
	return false;
}

//NO RANGE CHECKS
bool InputManager::IsKeyboardKeyDown_unsafe(int key, bool previousFrame) const
{
	if (previousFrame)
		return (m_pOldKeyboardState[key] & 0xF0) != 0;
	else
		return (m_pCurrKeyboardState[key] & 0xF0) != 0;
}

//NO RANGE CHECKS
bool InputManager::IsMouseButtonDown_unsafe(int button, bool previousFrame) const
{
	if (previousFrame)
		return (m_pOldKeyboardState[button] & 0xF0) != 0;
	else
		return (m_pCurrKeyboardState[button] & 0xF0) != 0;
}

#ifdef _DEBUG
void InputManager::SetMousePosition(bool previousFrame, POINT pnt)
{
	if (previousFrame)
		m_OldMousePosition = pnt;
	else
		m_CurrMousePosition = pnt;
}

void InputManager::SetMouseButtonDown(int button, bool previousFrame)
{
	if (button > 0x00 && button <= 0x06)
		SetMouseButtonDown_unsafe(button, previousFrame);
}

void InputManager::SetMouseButtonDown_unsafe(int button, bool previousFrame)
{
	if (previousFrame)
		m_pOldKeyboardState[button] |= 0xF0;
	else
		m_pCurrKeyboardState[button] |= 0xF0;;
}
#endif

//------------------------------------------------------------------------------
// GameSettings class definitions. Encapsulated the user defined game settings
//------------------------------------------------------------------------------
GameSettings::GameSettings():
	m_WindowTitle("Game Engine version 2_14 sept 2014"),
	m_WindowWidth(853),
	m_WindowHeight(480),
	m_bEnableConsole(false),
	m_bVSync(true)
{

}

GameSettings::~GameSettings() 
{

}

void GameSettings::SetWindowTitle(const String& titleRef)
{
	m_WindowTitle = String(titleRef);
}

void GameSettings::SetWindowWidth(int width)
{
	m_WindowWidth = width;
}

void GameSettings::SetWindowHeight(int height)
{
	m_WindowHeight = height;
}

void GameSettings::EnableConsole(bool state)
{
	m_bEnableConsole = state;
}

void GameSettings::EnableVSync(bool state)
{
	m_bVSync = state;
}

void GameSettings::EnableAntiAliasing(bool state)
{
	m_bEnableAntiAliasing = state;
}

String GameSettings::GetWindowTitle()
{
	return m_WindowTitle;
}

int GameSettings::GetWindowWidth()
{
	return m_WindowWidth;
}

int GameSettings::GetWindowHeight()
{
	return m_WindowHeight;
}

bool GameSettings::IsConsoleEnabled()
{
	return m_bEnableConsole;
}

bool GameSettings::IsVSync()
{
	return m_bVSync;
}

bool GameSettings::IsAntiAliasingEnabled()
{
	return m_bEnableAntiAliasing;
}
