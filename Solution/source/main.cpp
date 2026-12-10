/*
 * Menyoo PC - Grand Theft Auto V single-player trainer mod
 * Copyright (C) 2019  MAFINS
 * Adapted for GameHub Standard Native Mod Runtime ABI (gh_mod_api.h v1)
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 */
#include "main.h"
#include "GameHub/gh_adapter.h"

#include "Util\keyboard.h"
#include "Memory\GTAmemory.h"
#include "Util\FileLogger.h"
#include "Menu\Routine.h"
#include "Menu\Menu.h"
#include "Menu\MenuConfig.h"
#include "Submenus/Spooner/ImGuiSpooner.h"

#include <Windows.h>
#include <Psapi.h>
#include <sstream>
#include <string>

void MenyooOnGameHubInit(HMODULE selfModule)
{
	g_MainModule = GetModuleHandle(NULL);

	g_isEnhanced = [] {
		char path[MAX_PATH];
		GetModuleFileNameA(GetModuleHandleA(nullptr), path, MAX_PATH);

		const char* filename = strrchr(path, '\\');
		filename = filename ? filename + 1 : path;
		return (_stricmp(filename, "GTA5_Enhanced.exe") == 0);
	}();

	ige::menyooLogObject.Init();
	MenuConfig::ConfigInit();

	std::string gameName = g_isEnhanced ? "GTA5_Enhanced" : "GTA5";

	if (!GetModuleInformation(GetCurrentProcess(), g_MainModule, &g_MainModuleInfo, sizeof(g_MainModuleInfo)))
		addlog(ige::LogType::LOG_ERROR, "Unable to get MODULEINFO from " + gameName + ".exe");
	else
	{
		std::ostringstream moduleinfostream;
		moduleinfostream << "MODULEINFO: lpBaseofDll=" << g_MainModuleInfo.lpBaseOfDll
			<< ", SizeOfImage=" << g_MainModuleInfo.SizeOfImage
			<< ", EntryPoint=" << g_MainModuleInfo.EntryPoint;

		addlog(ige::LogType::LOG_INFO, moduleinfostream.str());
	}

	addlog(ige::LogType::LOG_TRACE, "Attempting to Setup Hooks");
	setupHooks();
	addlog(ige::LogType::LOG_TRACE, "Initialising GTAmemory");
	GTAmemory::Init();

	addlog(ige::LogType::LOG_TRACE, "Registering Script ThreadMenyooMain");
	scriptRegister(selfModule, ThreadMenyooMain);
	addlog(ige::LogType::LOG_TRACE, "Registering Script Thread_menu_loops2");
	scriptRegisterAdditionalThread(selfModule, ThreadMenuLoops2);

	addlog(ige::LogType::LOG_TRACE, "Registering Keyboard Handler");
	keyboardHandlerRegister(OnKeyboardMessage);
	addlog(ige::LogType::LOG_TRACE, "Finished Registering scripts");
}

void MenyooOnGameHubShutdown(HMODULE selfModule)
{
	sub::Spooner::ImGuiSpooner::Shutdown();
	scriptUnregister(selfModule);
	keyboardHandlerUnregister(OnKeyboardMessage);
	removeHooks();
}

BOOL APIENTRY DllMain(HMODULE hInstance, DWORD reason, LPVOID lpReserved)
{
	switch (reason)
	{
	case DLL_PROCESS_ATTACH:
		DisableThreadLibraryCalls(hInstance);
		GameHubAdapter::SetDllModule(hInstance);
		break;
	case DLL_PROCESS_DETACH:
		if (lpReserved == nullptr)
		{
			gh_mod_shutdown();
		}
		break;
	}
	return TRUE;
}
