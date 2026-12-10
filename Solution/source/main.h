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
#pragma once

#include <Windows.h>
#include "Util/GameVersionList.h"

/* textures (dispatched via GameHub GhRenderService) */

int createTexture(const char* texFileName);

void drawTexture(
	int id, int index, int level, int time,
	float sizeX, float sizeY, float centerX, float centerY,
	float posX, float posY, float rotation, float screenHeightScaleFactor,
	float r, float g, float b, float a);

typedef void(*PresentCallback)(void*);

void presentCallbackRegister(PresentCallback cb);
void presentCallbackUnregister(PresentCallback cb);

/* keyboard (dispatched via GameHub GhInputService) */

typedef void(*KeyboardHandler)(DWORD, WORD, BYTE, BOOL, BOOL, BOOL, BOOL);

void keyboardHandlerRegister(KeyboardHandler handler);
void keyboardHandlerUnregister(KeyboardHandler handler);

/* scripts & natives (dispatched via GameHub GhScriptFiberService) */

void scriptWait(DWORD time);
void scriptRegister(HMODULE module, void(*LP_SCRIPT_MAIN)());
void scriptRegisterAdditionalThread(HMODULE module, void(*LP_SCRIPT_MAIN)());
void scriptUnregister(HMODULE module);
void scriptUnregister(void(*LP_SCRIPT_MAIN)());

void nativeInit(UINT64 hash);
void nativePush64(UINT64 val);
PUINT64 nativeCall();

PUINT64 getGlobalPtr(int globalId);

/* world */

int worldGetAllVehicles(int* arr, int arrSize);
int worldGetAllPeds(int* arr, int arrSize);
int worldGetAllObjects(int* arr, int arrSize);
int worldGetAllPickups(int* arr, int arrSize);

/* misc */

BYTE* getScriptHandleBaseAddress(int handle);

#define X(name, str) name,
#define XV(name, val, str) name = val,

enum eGameVersion : int
{
	GAME_VERSION_LIST
	VER_SIZE
};

#undef X
#undef XV

eGameVersion getGameVersion();
