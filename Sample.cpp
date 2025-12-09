// Sample.cpp : Defines the entry point for the console application.
//

#include <chrono>
#include <iostream>
#include <tchar.h>

#include "HandleInput.h"
#include "CpuUsage.h"
#include "Razer\WyvrnAPI.h"
#include "Razer\WyvrnErrors.h"

using namespace std;
using namespace std::chrono;
using namespace WyvrnSDK;

const float MATH_PI = 3.14159f;

bool _gWyvrnInitialized = false;

CpuUsage _gUsage;

void PrintLegend()
{
	for (int i = 0; i < 25; ++i)
	{
		fprintf(stdout, "\r\n");
	}

	fprintf(stdout, "C++ WYVRN SDK GAME SAMPLE APP\r\n");
	fprintf(stdout, "\r\n");

	fprintf(stdout, "Use ESCAPE to QUIT.\r\n");
}

void Cleanup()
{
	if (WyvrnAPI::GetIsInitializedAPI())
	{
		if (_gWyvrnInitialized)
		{
			RZRESULT result = WyvrnAPI::CoreUnInit();
			WyvrnAPI::UninitAPI();
			if (result != RZRESULT_SUCCESS)
			{
				cerr << "Failed to uninitialize Wyvrn SDK! Result=" << result << endl;
				exit(1);
			}
		}
	}
}

int main()
{
	fprintf(stderr, "App launched!\r\n");

	WyvrnSDK::APPINFOTYPE appInfo = {};

	wcscpy_s(appInfo.Title, 256, L"Game Sample: Application");
	wcscpy_s(appInfo.Description, 1024, L"A C++ sample application using Razer Wyvrn SDK");
	wcscpy_s(appInfo.Author.Name, 256, L"Razer");
	wcscpy_s(appInfo.Author.Contact, 256, L"https://wyvrn.com");

	//    0x01 | // Utility. (To specifiy this is an utility application)
	//    0x02   // Game. (To specifiy this is a game);
	appInfo.Category = 1;

	RZRESULT result = WyvrnAPI::CoreInitSDK(&appInfo);
	if (result != RZRESULT_SUCCESS)
	{
		cerr << "Failed to initialize Wyvrn SDK!" << endl;
		WyvrnAPI::UninitAPI();
		exit(1);
	}
	Sleep(100); //wait for init
	
	_gWyvrnInitialized = true;
	
	HandleInput inputEscape = HandleInput(VK_ESCAPE);

	PrintLegend();

	while (true)
	{
		if (inputEscape.WasReleased(true))
		{
			WyvrnAPI::CoreUnInit();
			break;
		}
		WyvrnAPI::CoreSetEventName(L"Effect1");
		Sleep(1);
	}

	Cleanup();

	return 0;
}
