/*
 * GameHub Standard Native Mod Runtime ABI (gh_mod_api.h v1) Adapter for MenyooSP
 * Copyright (C) 2026 GameHub
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 */
#include "gh_adapter.h"
#include "../main.h"

#include <atomic>
#include <mutex>
#include <vector>

namespace GameHubAdapter
{
	const GhHostApi* g_host = nullptr;
	const GhScriptFiberService* g_script = nullptr;
	const GhInputService* g_input = nullptr;
	const GhRenderService* g_render = nullptr;
	HMODULE g_selfModule = nullptr;

	namespace
	{
		HMODULE s_dllModule = nullptr;
		std::atomic<bool> s_initialized{ false };
		std::mutex s_cbMutex;
		std::vector<KeyboardHandler> s_keyHandlers;
		bool s_keyTrampolineRegistered = false;
		int s_cachedGameVersion = -1;

		void GH_CALL GhKeyCallbackTrampoline(
			uint32_t key,
			uint16_t repeats,
			uint8_t scan_code,
			int32_t is_extended,
			int32_t is_with_alt,
			int32_t was_down_before,
			int32_t is_up_now)
		{
			std::vector<KeyboardHandler> snapshot;
			{
				std::lock_guard<std::mutex> lock(s_cbMutex);
				snapshot = s_keyHandlers;
			}
			for (KeyboardHandler cb : snapshot)
			{
				if (cb)
				{
					cb(
						static_cast<DWORD>(key),
						static_cast<WORD>(repeats),
						static_cast<BYTE>(scan_code),
						static_cast<BOOL>(is_extended),
						static_cast<BOOL>(is_with_alt),
						static_cast<BOOL>(was_down_before),
						static_cast<BOOL>(is_up_now));
				}
			}
		}

		eGameVersion MapBuildToGameVersion(int32_t build)
		{
			switch (build)
			{
			case 335:  return VER_1_0_335_2_STEAM;
			case 350:  return VER_1_0_350_1_STEAM;
			case 372:  return VER_1_0_372_2_STEAM;
			case 393:  return VER_1_0_393_2_STEAM;
			case 463:  return VER_1_0_463_1_STEAM;
			case 505:  return VER_1_0_505_2_STEAM;
			case 573:  return VER_1_0_573_1_STEAM;
			case 617:  return VER_1_0_617_1_STEAM;
			case 678:  return VER_1_0_678_1_STEAM;
			case 757:  return VER_1_0_757_2_STEAM;
			case 791:  return VER_1_0_791_2_STEAM;
			case 877:  return VER_1_0_877_1_STEAM;
			case 944:  return VER_1_0_944_2_STEAM;
			case 1011: return VER_1_0_1011_1_STEAM;
			case 1032: return VER_1_0_1032_1_STEAM;
			case 1103: return VER_1_0_1103_2_STEAM;
			case 1180: return VER_1_0_1180_2_STEAM;
			case 1290: return VER_1_0_1290_1_STEAM;
			case 1365: return VER_1_0_1365_1_STEAM;
			case 1493: return VER_1_0_1493_0_STEAM;
			case 1604: return VER_1_0_1604_0_STEAM;
			case 1737: return VER_1_0_1737_0_STEAM;
			case 1868: return VER_1_0_1868_0_STEAM;
			case 2060: return VER_1_0_2060_0_STEAM;
			case 2189: return VER_1_0_2189_0_STEAM;
			case 2215: return VER_1_0_2215_0_STEAM;
			case 2245: return VER_1_0_2245_0_STEAM;
			case 2372: return VER_1_0_2372_0_STEAM;
			case 2545: return VER_1_0_2545_0_STEAM;
			case 2612: return VER_1_0_2612_1_STEAM;
			case 2628: return VER_1_0_2628_2_STEAM;
			case 2699: return VER_1_0_2699_0_STEAM;
			case 2802: return VER_1_0_2802_0;
			case 2824: return VER_1_0_2824_0;
			case 2845: return VER_1_0_2845_0;
			case 2944: return VER_1_0_2944_0;
			case 3028: return VER_1_0_3028_0;
			case 3095: return VER_1_0_3095_0;
			case 3179: return VER_1_0_3179_0;
			case 3258: return VER_1_0_3258_0;
			case 3274: return VER_1_0_3274_0;
			case 3323: return VER_1_0_3323_0;
			case 3337: return VER_1_0_3337_0;
			case 3351: return VER_1_0_3351_0;
			case 3407: return VER_1_0_3407_0;
			case 3411: return VER_1_0_3411_0;
			case 3442: return VER_1_0_3442_0;
			case 3504: return VER_1_0_3504_0;
			case 3521: return VER_1_0_3521_0;
			case 3570: return VER_1_0_3570_0;
			case 3586: return VER_1_0_3586_0;
			case 3717: return VER_1_0_3717_0;
			case 3751: return VER_1_0_3751_0;
			case 3788: return VER_1_0_3788_0;
			case 3889: return VER_1_0_3889_0;
			default:   return VER_1_0_3889_0;
			}
		}
	}

	void SetDllModule(HMODULE hModule)
	{
		s_dllModule = hModule;
	}

	void Log(GhLogLevel level, const char* message)
	{
		if (g_host && g_host->log && message)
		{
			g_host->log(static_cast<int32_t>(level), "com.gamehub.gtav.menyoo", message);
		}
	}
}

// --- Internal runtime dispatchers (declared in main.h, zero ScriptHookV imports) ---

int createTexture(const char* texFileName)
{
	if (GameHubAdapter::g_render && GameHubAdapter::g_render->create_texture)
	{
		return GameHubAdapter::g_render->create_texture(texFileName);
	}
	return 0;
}

void drawTexture(
	int id, int index, int level, int time,
	float sizeX, float sizeY, float centerX, float centerY,
	float posX, float posY, float rotation, float screenHeightScaleFactor,
	float r, float g, float b, float a)
{
	if (GameHubAdapter::g_render && GameHubAdapter::g_render->draw_texture)
	{
		GameHubAdapter::g_render->draw_texture(
			id, index, level, time,
			sizeX, sizeY, centerX, centerY,
			posX, posY, rotation, screenHeightScaleFactor,
			r, g, b, a);
	}
}

void presentCallbackRegister(PresentCallback cb)
{
	if (cb && GameHubAdapter::g_render && GameHubAdapter::g_render->register_present_callback)
	{
		GameHubAdapter::g_render->register_present_callback(cb);
	}
}

void presentCallbackUnregister(PresentCallback cb)
{
	if (cb && GameHubAdapter::g_render && GameHubAdapter::g_render->unregister_present_callback)
	{
		GameHubAdapter::g_render->unregister_present_callback(cb);
	}
}

void keyboardHandlerRegister(KeyboardHandler handler)
{
	if (!handler) return;
	bool shouldRegisterTrampoline = false;
	{
		std::lock_guard<std::mutex> lock(GameHubAdapter::s_cbMutex);
		for (KeyboardHandler existing : GameHubAdapter::s_keyHandlers)
		{
			if (existing == handler) return;
		}
		GameHubAdapter::s_keyHandlers.push_back(handler);
		if (!GameHubAdapter::s_keyTrampolineRegistered)
		{
			GameHubAdapter::s_keyTrampolineRegistered = true;
			shouldRegisterTrampoline = true;
		}
	}
	if (shouldRegisterTrampoline && GameHubAdapter::g_input && GameHubAdapter::g_input->register_key_callback)
	{
		GameHubAdapter::g_input->register_key_callback(&GameHubAdapter::GhKeyCallbackTrampoline);
	}
}

void keyboardHandlerUnregister(KeyboardHandler handler)
{
	if (!handler) return;
	bool shouldUnregisterTrampoline = false;
	{
		std::lock_guard<std::mutex> lock(GameHubAdapter::s_cbMutex);
		auto& list = GameHubAdapter::s_keyHandlers;
		for (auto it = list.begin(); it != list.end(); )
		{
			if (*it == handler)
			{
				it = list.erase(it);
			}
			else
			{
				++it;
			}
		}
		if (list.empty() && GameHubAdapter::s_keyTrampolineRegistered)
		{
			GameHubAdapter::s_keyTrampolineRegistered = false;
			shouldUnregisterTrampoline = true;
		}
	}
	if (shouldUnregisterTrampoline && GameHubAdapter::g_input && GameHubAdapter::g_input->unregister_key_callback)
	{
		GameHubAdapter::g_input->unregister_key_callback(&GameHubAdapter::GhKeyCallbackTrampoline);
	}
}

void scriptWait(DWORD time)
{
	if (GameHubAdapter::g_script && GameHubAdapter::g_script->wait_ms)
	{
		GameHubAdapter::g_script->wait_ms(static_cast<uint32_t>(time));
	}
	else
	{
		Sleep(time);
	}
}

void scriptRegister(HMODULE module, void (*LP_SCRIPT_MAIN)())
{
	if (GameHubAdapter::g_script && GameHubAdapter::g_script->register_script)
	{
		GameHubAdapter::g_script->register_script(static_cast<void*>(module), LP_SCRIPT_MAIN);
	}
}

void scriptRegisterAdditionalThread(HMODULE module, void (*LP_SCRIPT_MAIN)())
{
	if (GameHubAdapter::g_script && GameHubAdapter::g_script->register_additional_script)
	{
		GameHubAdapter::g_script->register_additional_script(static_cast<void*>(module), LP_SCRIPT_MAIN);
	}
}

void scriptUnregister(HMODULE module)
{
	if (GameHubAdapter::g_script && GameHubAdapter::g_script->unregister_script)
	{
		GameHubAdapter::g_script->unregister_script(static_cast<void*>(module));
	}
}

void scriptUnregister(void (*LP_SCRIPT_MAIN)())
{
	if (GameHubAdapter::g_script && GameHubAdapter::g_script->unregister_script_fn)
	{
		GameHubAdapter::g_script->unregister_script_fn(LP_SCRIPT_MAIN);
	}
}

void nativeInit(UINT64 hash)
{
	if (GameHubAdapter::g_script && GameHubAdapter::g_script->native_begin)
	{
		GameHubAdapter::g_script->native_begin(static_cast<uint64_t>(hash));
	}
}

void nativePush64(UINT64 val)
{
	if (GameHubAdapter::g_script && GameHubAdapter::g_script->native_push_u64)
	{
		GameHubAdapter::g_script->native_push_u64(static_cast<uint64_t>(val));
	}
}

PUINT64 nativeCall()
{
	static UINT64 s_fallbackReturn[4] = {};
	if (GameHubAdapter::g_script && GameHubAdapter::g_script->native_call)
	{
		return reinterpret_cast<PUINT64>(GameHubAdapter::g_script->native_call());
	}
	s_fallbackReturn[0] = 0;
	return s_fallbackReturn;
}

PUINT64 getGlobalPtr(int globalId)
{
	if (GameHubAdapter::g_script && GameHubAdapter::g_script->get_global_ptr)
	{
		return reinterpret_cast<PUINT64>(GameHubAdapter::g_script->get_global_ptr(static_cast<int32_t>(globalId)));
	}
	return nullptr;
}

int worldGetAllVehicles(int* arr, int arrSize)
{
	if (GameHubAdapter::g_script && GameHubAdapter::g_script->world_get_vehicles)
	{
		return static_cast<int>(GameHubAdapter::g_script->world_get_vehicles(reinterpret_cast<int32_t*>(arr), static_cast<int32_t>(arrSize)));
	}
	return 0;
}

int worldGetAllPeds(int* arr, int arrSize)
{
	if (GameHubAdapter::g_script && GameHubAdapter::g_script->world_get_peds)
	{
		return static_cast<int>(GameHubAdapter::g_script->world_get_peds(reinterpret_cast<int32_t*>(arr), static_cast<int32_t>(arrSize)));
	}
	return 0;
}

int worldGetAllObjects(int* arr, int arrSize)
{
	if (GameHubAdapter::g_script && GameHubAdapter::g_script->world_get_objects)
	{
		return static_cast<int>(GameHubAdapter::g_script->world_get_objects(reinterpret_cast<int32_t*>(arr), static_cast<int32_t>(arrSize)));
	}
	return 0;
}

int worldGetAllPickups(int* arr, int arrSize)
{
	if (GameHubAdapter::g_script && GameHubAdapter::g_script->world_get_pickups)
	{
		return static_cast<int>(GameHubAdapter::g_script->world_get_pickups(reinterpret_cast<int32_t*>(arr), static_cast<int32_t>(arrSize)));
	}
	return 0;
}

BYTE* getScriptHandleBaseAddress(int handle)
{
	if (GameHubAdapter::g_script && GameHubAdapter::g_script->get_entity_base_address)
	{
		return reinterpret_cast<BYTE*>(GameHubAdapter::g_script->get_entity_base_address(static_cast<int32_t>(handle)));
	}
	return nullptr;
}

eGameVersion getGameVersion()
{
	if (GameHubAdapter::s_cachedGameVersion >= 0)
	{
		return static_cast<eGameVersion>(GameHubAdapter::s_cachedGameVersion);
	}
	if (GameHubAdapter::g_script && GameHubAdapter::g_script->get_game_build)
	{
		int32_t build = GameHubAdapter::g_script->get_game_build();
		eGameVersion ver = GameHubAdapter::MapBuildToGameVersion(build);
		GameHubAdapter::s_cachedGameVersion = static_cast<int>(ver);
		return ver;
	}
	return VER_1_0_3889_0;
}

// --- Required GameHub Native Mod ABI Exports ONLY ---

extern "C" GH_EXPORT int32_t GH_CALL gh_mod_init(const GhHostApi* host, const GhModInfo* mod_info)
{
	if (!host || host->api_version < GH_MOD_API_VERSION || !host->query_service)
	{
		return -1;
	}

	bool expected = false;
	if (!GameHubAdapter::s_initialized.compare_exchange_strong(expected, true))
	{
		return 0;
	}

	GameHubAdapter::g_host = host;
	GameHubAdapter::g_script = static_cast<const GhScriptFiberService*>(
		host->query_service(GH_SERVICE_SCRIPT_FIBER, GH_SERVICE_SCRIPT_FIBER_VERSION));
	GameHubAdapter::g_input = static_cast<const GhInputService*>(
		host->query_service(GH_SERVICE_INPUT, GH_SERVICE_INPUT_VERSION));
	GameHubAdapter::g_render = static_cast<const GhRenderService*>(
		host->query_service(GH_SERVICE_RENDER, GH_SERVICE_RENDER_VERSION));

	if (!GameHubAdapter::g_script || !GameHubAdapter::g_input)
	{
		GameHubAdapter::Log(GH_LOG_ERROR, "Required GameHub services (script_fiber/input) unavailable");
		GameHubAdapter::g_script = nullptr;
		GameHubAdapter::g_input = nullptr;
		GameHubAdapter::g_render = nullptr;
		GameHubAdapter::g_host = nullptr;
		GameHubAdapter::s_initialized.store(false);
		return -2;
	}

	GameHubAdapter::s_cachedGameVersion = -1;
	GameHubAdapter::g_selfModule = (mod_info && mod_info->module_handle)
		? reinterpret_cast<HMODULE>(mod_info->module_handle)
		: GameHubAdapter::s_dllModule;

	GameHubAdapter::Log(GH_LOG_INFO, "Initializing MenyooSP via GameHub Native Mod ABI v1");
	MenyooOnGameHubInit(GameHubAdapter::g_selfModule);
	GameHubAdapter::Log(GH_LOG_INFO, "MenyooSP initialization complete");
	return 0;
}

extern "C" GH_EXPORT void GH_CALL gh_mod_shutdown(void)
{
	bool expected = true;
	if (!GameHubAdapter::s_initialized.compare_exchange_strong(expected, false))
	{
		return;
	}

	GameHubAdapter::Log(GH_LOG_INFO, "Shutting down MenyooSP");
	MenyooOnGameHubShutdown(GameHubAdapter::g_selfModule);

	{
		std::lock_guard<std::mutex> lock(GameHubAdapter::s_cbMutex);
		if (GameHubAdapter::s_keyTrampolineRegistered && GameHubAdapter::g_input && GameHubAdapter::g_input->unregister_key_callback)
		{
			GameHubAdapter::g_input->unregister_key_callback(&GameHubAdapter::GhKeyCallbackTrampoline);
		}
		GameHubAdapter::s_keyHandlers.clear();
		GameHubAdapter::s_keyTrampolineRegistered = false;
	}

	GameHubAdapter::s_cachedGameVersion = -1;
	GameHubAdapter::g_script = nullptr;
	GameHubAdapter::g_input = nullptr;
	GameHubAdapter::g_render = nullptr;
	GameHubAdapter::g_host = nullptr;
}
