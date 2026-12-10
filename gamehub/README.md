# MenyooSP for GameHub (`com.gamehub.gtav.menyoo`)

This directory adapts `MenyooSP` (GPL-3.0) for the GameHub Mod Ecosystem (`steam:271590`, Grand Theft Auto V Legacy) using **GameHub Standard Mod Interfaces** (`gamehub.plugin`, `gamehub.assets`, `gamehub.writeback`) and the **GameHub Standard Native Mod Runtime ABI** (`gh_mod_api.h` v1) provided by [`gta5-mod-loader`](../../../gta5-mod-loader/main/README.md) (`v2.0.0`).

## Native Integration

- `Solution/source/GameHub/gh_adapter.h` & `gh_adapter.cpp`: Exports only `gh_mod_init` and `gh_mod_shutdown`, querying `"gamehub.script_fiber"`, `"gamehub.input"`, and `"gamehub.render"` from `GhHostApi` with zero `ScriptHookV.dll` imports.
- `Solution/source/main.cpp`: Performs initialization in `gh_mod_init` and teardown in `gh_mod_shutdown` instead of `DllMain`.
- Output binary: `Solution/source/_Build/bin/Release/Menyoo.ghmod.dll`.

## Package Layout

- `gamehub/mod.json`: Declarative mod manifest (`gamehub.plugin`, `gamehub.assets`, `gamehub.writeback`).
- `gamehub.pack.json`: Staging specification that combines `Menyoo.ghmod.dll` and `Solution/source/_Build/bin/Release/menyooStuff` into `dist/com.gamehub.gtav.menyoo-2.5.0.zip`.

## Local Validation & Packaging

Build `Solution/source/_Build/bin/Release/Menyoo.ghmod.dll` (Release x64 via Premake5 + MSBuild), then run:

```bash
node ../../../mod-sdk/Mod-SDK/bin/gh-mod.mjs validate . --loader ../../gta5-mod-loader/main
node ../../../mod-sdk/Mod-SDK/bin/gh-mod.mjs pack . --loader ../../gta5-mod-loader/main
```
