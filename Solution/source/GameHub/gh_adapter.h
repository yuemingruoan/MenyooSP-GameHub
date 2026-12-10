/*
 * GameHub Standard Native Mod Runtime ABI (gh_mod_api.h v1) Adapter for MenyooSP
 * Copyright (C) 2026 GameHub
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 */
#pragma once

#include <Windows.h>
#include "gh_mod_api.h"

namespace GameHubAdapter
{
	extern const GhHostApi* g_host;
	extern const GhScriptFiberService* g_script;
	extern const GhInputService* g_input;
	extern const GhRenderService* g_render;
	extern HMODULE g_selfModule;

	void SetDllModule(HMODULE hModule);
	void Log(GhLogLevel level, const char* message);
}

// Implemented in main.cpp and invoked from gh_mod_init / gh_mod_shutdown.
void MenyooOnGameHubInit(HMODULE selfModule);
void MenyooOnGameHubShutdown(HMODULE selfModule);

extern "C" GH_EXPORT int32_t GH_CALL gh_mod_init(const GhHostApi* host, const GhModInfo* mod_info);
extern "C" GH_EXPORT void GH_CALL gh_mod_shutdown(void);
