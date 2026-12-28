/*
* Menyoo PC - Grand Theft Auto V single-player trainer mod
* Copyright (C) 2019  MAFINS
*
* This program is free software: you can redistribute it and/or modify
* it under the terms of the GNU General Public License as published by
* the Free Software Foundation, either version 3 of the License, or
* (at your option) any later version.
*/
#include "Language.h"

#include "..\Util\ExePath.h"
#include "..\Util\FileLogger.h"
#include "..\Menu\Menu.h"
#include "..\Natives\natives2.h"

#include <algorithm>
#include <cstring>
#include <fstream>
#include <json\single_include\nlohmann\json.hpp>
#include <set>
using Json = nlohmann::json;

namespace Language
{
	std::vector<Lang> allLangs;
	Lang* selectedLang = nullptr;
	std::string configLangName = std::string();

	static bool IsChineseName(const std::string& name)
	{
		return _strnicmp(name.c_str(), "Chinese", 7) == 0
			|| _stricmp(name.c_str(), "zh") == 0
			|| _strnicmp(name.c_str(), "zh_", 3) == 0
			|| _strnicmp(name.c_str(), "zh-", 3) == 0;
	}

	static int LoadSelectedLang(Lang* langPtr)
	{
		std::for_each(allLangs.begin(), allLangs.end(), [](Lang& l) { l.Dictionary().clear(); });
		selectedLang = langPtr;
		if (langPtr == nullptr)
			return 0;

		std::ifstream stream(langPtr->GetFilePath());
		try
		{
			Json doc = Json::parse(stream);
			langPtr->Dictionary() = doc;
			addlog(ige::LogType::LOG_INFO, "Loaded language file " + langPtr->GetFilePath());
			return 0;
		}
		catch (...)
		{
			addlog(ige::LogType::LOG_ERROR, "Unable to load language file " + langPtr->GetFilePath());
			selectedLang = nullptr;
			return -1;
		}
	}


	Lang::Lang(std::string aName, std::string aFilePath)
	{
		this->filepath = aFilePath;
		this->name = aName;
		this->pairs.clear();
	}

	std::string Lang::Translate(std::string text)
	{
		static std::set<std::string> reported_missing;

		auto it = this->pairs.find(text);
		if (it != this->pairs.end()) {
			return it->second;
		}

		if (reported_missing.insert(text).second)
		{
			addlog(ige::LogType::LOG_ERROR, "Missing translation for: " + text);
		}
		this->pairs[text] = text;
		return text;
	}

	std::string TranslateToSelected(std::string text)
	{
		if (selectedLang != nullptr)
			return selectedLang->Translate(text);
		else
		{
			return text;
		}
	}

	int Init()
	{
		allLangs.clear();
		selectedLang = nullptr;

		const std::string& dirpath = GetPathffA(Pathff::Language, false);
		std::vector<std::string> allFiles;
		const std::string& ext = ".json";
		get_all_filenames_with_extension(dirpath, ext, allFiles, false);

		for (const std::string& fn : allFiles)
		{
			const std::string& filePath = dirpath + "\\" + fn + ext;

			Lang lang(fn, filePath);
			allLangs.push_back(lang);
		}

		SetSelectedLangFromConfig();

		return 0;
	}

	std::string GetSelectedLangTitle()
	{
		if (selectedLang != nullptr)
			return selectedLang->GetName();
		return configLangName.empty() ? "English" : configLangName;
	}
	int SetSelectedLangFromConfig()
	{
		std::for_each(allLangs.begin(), allLangs.end(), [](Lang& l) { l.Dictionary().clear(); });

		if (configLangName.empty() || _stricmp(configLangName.c_str(), "English") == 0 || _stricmp(configLangName.c_str(), "auto") == 0)
		{
			selectedLang = nullptr;
			return 0;
		}
		for (auto& lang : allLangs)
		{
			if (_stricmp(lang.GetName().c_str(), configLangName.c_str()) == 0)
			{
				return LoadSelectedLang(&lang);
			}
		}

		addlog(ige::LogType::LOG_ERROR, "Cannot find selected language in memory. Resetting to default");
		configLangName.clear();
		selectedLang = nullptr;
		return -1;
	}
	int SetSelectedLangFromString(std::string aName)
	{
		configLangName = aName;
		return SetSelectedLangFromConfig();
	}
	void SetSelectedLang(Lang* ptr)
	{
		configLangName.clear();
		selectedLang = ptr;
		if (ptr != nullptr)
			configLangName = selectedLang->GetName();
		else
			configLangName = "English";
		SetSelectedLangFromConfig();
	}
	void ResetSelectedLang()
	{
		configLangName = "English";
		selectedLang = nullptr;
	}
	void AutoSelectForGameLanguageIfUnset()
	{
		// Only auto-select when user has not pinned an explicit language in menyooConfig.ini.
		if (!configLangName.empty() && _stricmp(configLangName.c_str(), "auto") != 0)
			return;
		if (selectedLang != nullptr)
			return;

		// GTA V LOCALIZATION::GET_CURRENT_LANGUAGE(): 9 = Chinese Traditional, 12 = Chinese Simplified.
		int gameLang = GET_CURRENT_LANGUAGE();
		if (gameLang != 9 && gameLang != 12)
			return;

		for (auto& lang : allLangs)
		{
			if (IsChineseName(lang.GetName()))
			{
				if (LoadSelectedLang(&lang) == 0)
				{
					addlog(ige::LogType::LOG_INFO, "Auto-selected Chinese language for GTA V Chinese locale (" + std::to_string(gameLang) + ").");
				}
				return;
			}
		}
	}
	bool IsChineseSelected()
	{
		return selectedLang != nullptr && IsChineseName(selectedLang->GetName());
	}
	signed char ResolveSafeFont(signed char font)
	{
		// In GTA V Chinese locale, fonts 0 (ChaletLondon) and 4 (ChaletComprime) map to CJK glyphs,
		// while fonts 1 (HouseScript), 2 (Monospace), and 7 (Pricedown) render missing-glyph boxes.
		if (IsChineseSelected() && (font == 1 || font == 2 || font == 7))
			return 0;
		return font;
	}

}
