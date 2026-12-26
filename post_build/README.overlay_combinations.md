# GSE Overlay — Special K / ReShade / Overlay Combinations

This guide explains how to run the experimental Windows build with every supported combination of Special K, ReShade, the native GSE overlay and the ReShade addon overlay, and how to switch between them safely.

The helper script in `tools/overlay_switcher/` can configure these combinations for you, back up your original files, and restore them later.

---

## 1. What is being combined?

### 1.0 Where the files go

The emulator has two relevant folders. They are the same folder in many games, but several engines and packaging styles put them in different places:

- **Unreal Engine 4/5 games** usually have a launcher exe in the game root, the real shipping exe under `<Project>\Binaries\Win64`, and `steam_api64.dll` under `Engine\Binaries\ThirdParty\Steamworks\Steamv###\Win64`. Examples seen in a local Steam library: Ghostrunner (`Steamv147`), Hogwarts Legacy (`Steamv165`), RoboCop Rogue City (`Steamv153`), The Talos Principle 2 (`Steamv153`), Senua's Saga: Hellblade II (`Steamv153`), Still Wakes the Deep (`Steamv157`), and Until Dawn (`Windows\Engine\...`).
- **Unity games** can keep `steam_api64.dll` under `<Game>_Data\Plugins` or `<Game>_Data\Plugins\x86_64`, with the game exe in the root folder. Example: `DuckSeasonPC\DuckSeasonPC.exe` with `DuckSeasonPC_Data\Plugins\steam_api64.dll` (some Unity games also have a duplicate copy next to the exe).
- **Source / RTX Remix games** can have the game exe in the root and `steam_api.dll` under `bin` (for example `Portal RTX` / `Portal Prelude RTX` have `hl2.exe` in the root and `bin\steam_api.dll`).
- **Wrapper/launcher-managed games** (for example EA's `__overlay` folder used by Battlefield 1/Battlefield V) may keep the Steam API DLL in a subfolder or wrapper folder that the launcher loads.
- **Godot/GDExtension or other native-plugin games** can load the Steam DLL from a plugin folder such as `addons`, `bin` or `lib`.

What belongs where:

| Folder | What belongs there |
|--------|--------------------|
| Game executable / proxy folder | the game `.exe`, the Special K or ReShade proxy DLL (`d3d9.dll`, `dxgi.dll`, `d3d11.dll`, etc.), `ReShade64.dll` when ReShade is used through Special K, the Special K proxy `<proxy-name>.ini`, and `gse_overlay.addon64` |
| Steam API / config folder | `steam_api64.dll` and `steam_settings\configs.overlay.ini` (and the rest of `steam_settings`) |

The proxy DLL and ReShade addon must be next to the **game executable** because that is where the game/ReShade loads them from. `steam_settings` must be next to **`steam_api64.dll`** because the emulator resolves its settings path from the emulator DLL location by default (it can be overridden with the `GseAppPath` environment variable).

For example, a UE4/UE5 game may look like:

```text
Game\Binaries\Win64\Game.exe
Game\Binaries\Win64\dxgi.dll              <- Special K or ReShade proxy
Game\Binaries\Win64\ReShade64.dll         <- optional ReShade through Special K
Game\Binaries\Win64\gse_overlay.addon64   <- optional ReShade addon
Game\Engine\Binaries\ThirdParty\Steamworks\Steamv157\Win64\steam_api64.dll
Game\Engine\Binaries\ThirdParty\Steamworks\Steamv157\Win64\steam_settings\configs.overlay.ini
```

In Unreal games, `-GameDir` should point to the folder containing the **real shipping exe** that loads the renderer (usually `<Project>\Binaries\Win64`), not necessarily the small launcher exe in the game root. In Unity games, `-GameDir` is the folder with the Unity game exe, while `-SteamApiDir` is the `_Data\Plugins` folder.

If a game ships more than one copy of `steam_api64.dll` (some Unity builds keep copies in both the root and `_Data\Plugins`), point `-SteamApiDir` at the copy the game actually loads. The emulator resolves `steam_settings` from the `steam_api64.dll` folder unless the `GseAppPath` environment variable overrides it.

There are three independent choices inside those folders.

### 1.1 Special K mode

| Mode | What is in the executable folder | Notes |
|------|----------------------------------|-------|
| None | no Special K proxy, no SKIF injection | Use when testing without Special K |
| Special K local proxy | `SpecialK64.dll` copied as the game's proxy DLL (`d3d9.dll`, `dxgi.dll`, etc.) | Only one tool can own that proxy DLL name |
| Special K global (SKIF) | no local Special K proxy file | The emulator starts SKIF asynchronously with `auto_inject_specialk=1`, or you start SKIF manually |

The local proxy filename depends on the game's renderer:

- Direct3D 9: `d3d9.dll`
- Direct3D 10/11/12 (DXGI based): usually `dxgi.dll` or `d3d11.dll`
- OpenGL: `opengl32.dll`

Only one proxy DLL can exist for a given name. The helper script tries to detect the existing Special K/ReShade proxy. Pass `-ProxyDll` if it cannot detect one, for example `-ProxyDll d3d9.dll`.

### 1.2 ReShade mode

| Mode | What is in the executable folder | Notes |
|------|----------------------------------|-------|
| None | no `ReShade64.dll`, no ReShade proxy | |
| ReShade local proxy | the ReShade 64-bit DLL renamed/copied as the game's proxy DLL | Cannot share the proxy DLL name with Special K local proxy |
| ReShade through Special K | `ReShade64.dll` next to the game executable | Works with Special K local proxy and SKIF global injection |

Details for ReShade through Special K:

- With **Special K local proxy**, keep `ReShade64.dll` next to the game exe and ensure the Special K proxy INI (`<proxy-name>.ini`, for example `d3d9.ini`) contains:

  ```ini
  [Import.ReShade64]
  Architecture=x64
  Filename=ReShade64.dll
  Role=ThirdParty
  When=Lazy
  ```

  Special K's local proxy INIs are UTF-16LE. Edit them with a Unicode-aware editor or let the helper script update them.

- With **SKIF global injection**, keep `ReShade64.dll` next to the game exe. Special K detects and loads it as a plugin. If a previous run left `[SpecialK.Plugins] ReShade=false` in `%LOCALAPPDATA%\Programs\Special K\Profiles\<GameExeName>\SpecialK.ini`, set it to `true` or let Special K recreate the profile.

- The emulator automatically disables Special K's ReShade plugin when it detects ReShade as a **local proxy** (for example SKIF global + ReShade proxy), so that combination does not load ReShade twice.

### 1.3 Overlay renderer

| Backend | `gse_overlay.addon64` | `configs.overlay.ini` | Notes |
|---------|-----------------------|-----------------------|-------|
| Native only | absent/removed | `enable_experimental_overlay=1`, `enable_experimental_bridge=0` | Uses the built-in ingame_overlay renderer |
| ReShade addon only | present | `enable_experimental_overlay=0`, `enable_experimental_bridge=1` | No native renderer hook; native screenshot capture path is unavailable |
| Both | present | `enable_experimental_overlay=1`, `enable_experimental_bridge=1` | ReShade addon renders while the native hook stays loaded for bridge/screenshot support |

The ReShade addon requires ReShade to be loaded (either as a local proxy or through Special K). It cannot run with a `none` or Special K-only tool setup.

The addon file extension must stay `.addon64` (64-bit) or `.addon` (32-bit). ReShade never loads a plain `.dll` as an addon.

---

## 2. Supported combinations matrix

| Tool combination | Special K | ReShade | Native overlay | ReShade addon overlay | Notes |
|------------------|-----------|---------|:--------------:|:---------------------:|-------|
| `none` | none | none | Yes | No | No ReShade renderer available |
| `reshade-proxy` | none | local proxy | Yes | Yes | |
| `specialk-proxy` | local proxy | none | Yes | No | |
| `specialk-proxy+reshade` | local proxy | through Special K | Yes | Yes | Needs `ReShade64.dll` and the `<proxy>.ini` import |
| `skif` | global SKIF | none | Yes | No | Emulator can start SKIF automatically |
| `skif+reshade` | global SKIF | through Special K | Yes | Yes | Keep `ReShade64.dll` next to the game exe |
| `skif+reshade-proxy` | global SKIF | local proxy | Yes | Yes | Emulator disables Special K's ReShade plugin automatically |
| Special K local proxy + ReShade local proxy | local proxy | local proxy | — | — | **Not supported**: both want the same proxy DLL name |

In the table, "native overlay" means the ReShade addon is removed/disabled. "ReShade addon overlay" means `gse_overlay.addon64` is present and ReShade is loaded.

---

## 3. Manual switching instructions

Use these steps if you do not want to use the helper script. Always keep a backup of files you replace.

### 3.1 Switch the overlay backend

**Native overlay only**

1. Remove `gse_overlay.addon64` from the game folder (or move it out of the folder).
2. In `steam_settings/configs.overlay.ini` set:
   ```ini
   [overlay::general]
   enable_experimental_overlay=1

   [overlay::reshade]
   enable_experimental_bridge=0
   ```

**ReShade addon only**

1. Copy `gse_overlay.addon64` next to the game executable.
2. Make sure ReShade is loaded (proxy or through Special K).
3. Set:
   ```ini
   [overlay::general]
   enable_experimental_overlay=0

   [overlay::reshade]
   enable_experimental_bridge=1
   ```

**Both native hook and ReShade addon**

1. Keep `gse_overlay.addon64` next to the game executable.
2. Set:
   ```ini
   [overlay::general]
   enable_experimental_overlay=1

   [overlay::reshade]
   enable_experimental_bridge=1
   ```

### 3.2 Switch Special K mode

**Use Special K local proxy**

1. Copy `SpecialK64.dll` from the Special K installation to the game folder and name it after the game's proxy DLL, for example `d3d9.dll`.
2. Do not keep a ReShade proxy under the same proxy DLL name.
3. Set `auto_inject_specialk=0` in `[overlay::specialk]` (and stop any running SKIF service if it was injecting globally).
4. If using ReShade through Special K, also place `ReShade64.dll` and add the `[Import.ReShade64]` block to `<proxy-name>.ini` as shown above.

**Use SKIF global injection**

1. Remove the local Special K proxy DLL (for example `d3d9.dll`) from the game folder, or restore the game's original file.
2. Set `auto_inject_specialk=1` in `[overlay::specialk]` if you want the emulator to start SKIF, or set it to `0` and start SKIF yourself.
3. On Windows, the emulator waits for injection asynchronously, so game startup should not freeze. The first cold SKIF startup can take a few seconds before Special K is visible.
4. If you use ReShade through Special K globally, keep `ReShade64.dll` next to the game executable.

### 3.3 Switch ReShade mode

**Use ReShade local proxy**

1. Copy the ReShade 64-bit DLL to the game folder under the game's proxy DLL name, for example `d3d9.dll`.
2. Keep `ReShade64.dll` if you also want the ReShade addon to be available.
3. Do not use Special K local proxy at the same time. If you need Special K too, use SKIF global injection (`skif+reshade-proxy`).

**Use ReShade through Special K**

1. Make sure the proxy DLL is Special K (local proxy) or that SKIF global injection is active.
2. Copy the ReShade 64-bit DLL to `ReShade64.dll` in the game folder.
3. For Special K local proxy, add the `[Import.ReShade64]` block to `<proxy-name>.ini`.
4. For SKIF global, keep `ReShade64.dll` next to the game exe; Special K loads it as a plugin.

### 3.4 If you use the game's proxy configuration files

Special K local proxy stores its per-API settings in `<proxy-name>.ini` next to the proxy DLL (for example `d3d9.ini`). That file is UTF-16LE. If your file does not have an `[Import.ReShade64]` section and you use ReShade through Special K, add one with the values from section 1.2, or use the helper script.

---

## 4. Helper script

The helper script automates all of the changes above, backs up original files and restores them byte-for-byte.

Files:

- [overlay_switcher.ps1](../tools/overlay_switcher/overlay_switcher.ps1)
- [overlay_switcher.bat](../tools/overlay_switcher/overlay_switcher.bat)

Requirements:

- Windows
- PowerShell 5.1 or newer (Windows 10/11 has it built in)
- 64-bit game (the default files are `SpecialK64.dll`, `ReShade64.dll` and `gse_overlay.addon64`)

### 4.1 Interactive mode

Double-click `overlay_switcher.bat` (or run it with no arguments). It prompts for:

1. The game folder (the folder containing the game executable; proxy DLLs, `ReShade64.dll` and `gse_overlay.addon64` go here).
2. If `steam_settings\configs.overlay.ini` is not found there, the Steam API folder containing `steam_api64.dll` and `steam_settings` (leave blank to use auto-detection or the same folder).
3. A tool combination.
4. An overlay backend: native, ReShade addon only, or both.
5. The proxy DLL name (blank auto-detects the existing Special K/ReShade proxy).
6. Whether to launch the game after applying.

### 4.2 Command-line examples

Show the current state (single-folder layout):

```bat
tools\overlay_switcher\overlay_switcher.bat -GameDir "F:\Games\My Game\Binaries\Win64" -Status
```

UE4/UE5 or other split-folder layout — pass both the executable folder and the Steam API folder:

```bat
tools\overlay_switcher\overlay_switcher.bat -GameDir "F:\Game\Binaries\Win64" -SteamApiDir "F:\Game\Engine\Binaries\ThirdParty\Steamworks\Steamv157\Win64" -Status

tools\overlay_switcher\overlay_switcher.bat -GameDir "F:\Game\Binaries\Win64" -SteamApiDir "F:\Game\Engine\Binaries\ThirdParty\Steamworks\Steamv157\Win64" -Tool specialk-proxy+reshade -Overlay addon -ProxyDll dxgi.dll
```

When `-SteamApiDir` is omitted, the switcher uses `-GameDir` if `steam_settings\configs.overlay.ini` is there; otherwise it tries to auto-detect the folder from:

- Unity `<Game>_Data\Plugins` or `<Game>_Data\Plugins\x86_64`
- Unreal `Engine\Binaries\ThirdParty\Steamworks\Steamv*\Win64` relative to the project/game root

Pass `-SteamApiDir` explicitly if auto-detection picks the wrong folder, for example when a game contains multiple `steam_api64.dll` copies. After a split-folder combination has been applied once, the switcher remembers `-SteamApiDir` for later `-Status` / `-Restore` calls on that game folder.

List combinations:

```bat
tools\overlay_switcher\overlay_switcher.bat -List
```

Switch to SKIF global + ReShade through Special K, ReShade addon overlay:

```bat
tools\overlay_switcher\overlay_switcher.bat -GameDir "F:\Games\My Game\Binaries\Win64" -Tool skif+reshade -Overlay addon -ProxyDll d3d9.dll
```

Switch to Special K local proxy + ReShade through Special K, native overlay, and launch the game:

```bat
tools\overlay_switcher\overlay_switcher.bat -GameDir "F:\Games\My Game\Binaries\Win64" -Tool specialk-proxy+reshade -Overlay native -ProxyDll d3d9.dll -Launch -GameExe HatinTimeGame.exe
```

Switch to ReShade local proxy only, native overlay:

```bat
tools\overlay_switcher\overlay_switcher.bat -GameDir "F:\Games\My Game\Binaries\Win64" -Tool reshade-proxy -Overlay native -ProxyDll d3d9.dll
```

Restore the original game files and config:

```bat
tools\overlay_switcher\overlay_switcher.bat -GameDir "F:\Games\My Game\Binaries\Win64" -Restore
```

### 4.3 Options

| Option | Meaning |
|--------|---------|
| `-GameDir <path>` | Game executable folder where proxy DLLs, `ReShade64.dll`, `<proxy-name>.ini` and `gse_overlay.addon64` go |
| `-SteamApiDir <path>` | Folder containing `steam_api64.dll` and `steam_settings\configs.overlay.ini`; defaults to the previously used folder, `-GameDir`, or auto-detected Unity/Unreal layout |
| `-Tool <name>` | `none`, `specialk-proxy`, `specialk-proxy+reshade`, `skif`, `skif+reshade`, `skif+reshade-proxy`, or `reshade-proxy` |
| `-Overlay <name>` | `native`, `addon`, or `both` |
| `-ProxyDll <name>` | Proxy filename to use; blank auto-detects an existing Special K/ReShade proxy |
| `-SpecialKPath <path>` | `SpecialK64.dll` or Special K install folder (defaults to `%LOCALAPPDATA%\Programs\Special K\SpecialK64.dll`) |
| `-ReShadePath <path>` | ReShade 64-bit DLL or folder containing `ReShade64.dll` (defaults to `ReShade64.dll` in the game folder) |
| `-AddonPath <path>` | `gse_overlay.addon64` or folder containing it |
| `-ManualSkif` | For SKIF combinations, leave `auto_inject_specialk=0`; start SKIF yourself |
| `-Launch` | Start the game after applying |
| `-GameExe <name>` | Executable name to launch; needed when the folder contains several `.exe` files |
| `-Status` | Show current files and `configs.overlay.ini` keys |
| `-Restore` | Restore the original files/config and remove the backup folder |
| `-List` | Show supported combinations |
| `-Interactive` | Force the interactive menu |

### 4.4 What the script stores

On the first apply, the script creates `GSE Overlay Switcher` inside the game executable folder:

- `original\game\` — original copies of files in the executable folder (`d3d9.dll`, `ReShade64.dll`, `gse_overlay.addon64`, `<proxy-name>.ini`, etc.)
- `original\steamapi\` — original copies of files in the Steam API folder (`steam_settings\configs.overlay.ini`)
- `sources\` — cached copies of `SpecialK64.dll`, `ReShade64.dll` and `gse_overlay.addon64` so switching back does not require re-entering paths
- `current.txt` / `current-proxy.txt` — most recently applied combination, including the remembered `-SteamApiDir`

`-Restore` copies the original files back, removes files that were originally absent, and removes the `GSE Overlay Switcher` folder.

---

## 5. Verifying and troubleshooting

- Launch the game and press `Shift+Tab` (or the configured `key_combo`) to open the overlay.
- In the overlay's Display Info panel, press **Copy diagnostics**:
  - `Path: Native overlay` means the native renderer is active.
  - `Path: ReShade Addon` with `bridge ABI v21` means the ReShade addon is active.
  - `native hook: ready=... started=...` shows the native hook state when both/native are enabled.
- Check `EMU_MISSING_INTERFACE.txt` next to the game exe for detected Special K/ReShade tools and any conflict warnings.
- If the ReShade addon does not load:
  - Confirm ReShade is actually loaded (proxy or through Special K).
  - Confirm the file is named `gse_overlay.addon64` (not `.dll`).
  - Use a ReShade build that supports addons (ReShade v5.0+; Vulkan layer `RESHADE_ADDON == 1` builds skip external addons).
- If ReShade through Special K local proxy does not load:
  - Confirm `ReShade64.dll` is next to the game exe.
  - Confirm `<proxy-name>.ini` has the `[Import.ReShade64]` block.
- If SKIF global injection does not appear immediately:
  - `auto_inject_specialk=1` starts SKIF asynchronously; wait a few seconds for the first cold start, or start SKIF manually and launch the game.
  - Check `%LOCALAPPDATA%\Programs\Special K\SKIF.log` and `Profiles\<GameExeName>\logs\SpecialK.log`.
- Special K local proxy + ReShade local proxy is intentionally unsupported because both need the same proxy DLL filename. Use `skif+reshade-proxy` or `specialk-proxy+reshade` instead.
- If the switcher reports `Missing steam_settings\configs.overlay.ini` for a UE4/UE5, Unity or other split-folder game, pass `-SteamApiDir` pointing to the folder containing `steam_api64.dll` and `steam_settings`. The proxy DLL, `ReShade64.dll` and addon still belong in the executable folder (`-GameDir`). If the game has multiple `steam_api64.dll` copies, choose the one actually loaded by the game.
- If you use the `addon` backend, there is no native capture path, so native screenshot support is unavailable. Use `both` if you need native screenshot support while the addon renders.

---

## See also

- [README.release.md](README.release.md) — general emulator usage and overlay setup
- [README.reshade_addon.md](README.reshade_addon.md) — ReShade addon installation and requirements
- [configs.overlay.EXAMPLE.ini](steam_settings.EXAMPLE/configs.overlay.EXAMPLE.ini) — all overlay settings and comments
