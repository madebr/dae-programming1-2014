//-----------------------------------------------------------------
// Game Engine WinMain Function
// C++ Source - GameWinMain.cpp - version v2_14 sept 2014 
// Copyright DAE Programming Team
// http://www.digitalartsandentertainment.be/
//-----------------------------------------------------------------

//-----------------------------------------------------------------
// Include Files
//-----------------------------------------------------------------
#include "GameWinMain.h"
#include "GameEngine.h"

#include <crtdbg.h>

#include <initguid.h>
#include <dxgidebug.h>

#include "AbstractGameFactory.h"

	
//-----------------------------------------------------------------
// Defines
//-----------------------------------------------------------------

#define GAME_ENGINE (GameEngine::GetSingleton())

//-----------------------------------------------------------------
// Windows Functions
//-----------------------------------------------------------------

int Main(HINSTANCE hInstance, HINSTANCE hPrevInstance, PSTR szCmdLine, int iCmdShow, AGFactory *factory)
{
	//notify user if heap is corrupt
	HeapSetInformation(NULL, HeapEnableTerminationOnCorruption, NULL,0);

	// Enable run-time memory leak check for debug builds.
	#if defined(DEBUG) | defined(_DEBUG)
		_CrtSetDbgFlag( _CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF );

		typedef HRESULT(__stdcall *fPtr)(const IID&, void**); 
		HMODULE hDll = LoadLibrary(TEXT("dxgidebug.dll"));
		_ASSERT(hDll != nullptr);
		IDXGIDebug* pDXGIDebug = nullptr;
		if (hDll)
		{
			fPtr DXGIGetDebugInterface = (fPtr)GetProcAddress(hDll, "DXGIGetDebugInterface");

			DXGIGetDebugInterface(__uuidof(IDXGIDebug), (void**)&pDXGIDebug);
		}
		//_CrtSetBreakAlloc(334);
	#endif
		
	/////////////////////////////////////////////////////
#ifdef _DEBUG
	String::SetCounter(0);
#endif

	if (GameEngine::GetSingleton() == nullptr) return EXIT_FAILURE; // create the game engine and exit if it fails
	int returnValue = 0;

	for (AbstractGame *g : *factory)
	{
#ifdef _DEBUG
#endif
		returnValue |= GameEngine::GetSingleton()->SetGame(g)->Run(hInstance, iCmdShow);
#ifdef _DEBUG
		_ASSERT(0 == String::GetCounter());
#endif

	}

	/////////////////////////////////////////////////////


#if defined(DEBUG) | defined(_DEBUG)
	// unresolved external  
	if (pDXGIDebug)
	{
		pDXGIDebug->ReportLiveObjects(DXGI_DEBUG_ALL, DXGI_DEBUG_RLO_ALL);
		pDXGIDebug->Release();
	}
	if (hDll)
	{
		BOOL res = FreeLibrary(hDll);
		_ASSERT(res);
	}
#endif

	return returnValue;

}
