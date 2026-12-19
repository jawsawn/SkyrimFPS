# SkyrimFPS

Runs Skyrim Special/Anniversary Edition at 120 FPS with correct physics speed. It is a single DLL: no SKSE, no plugins, no INI edits.

Tested on game version **1.7.104.0** (Steam).

## Install

1. Copy [`dinput8.dll`](dist/dinput8.dll) and [`SkyrimFPS.ini`](dist/SkyrimFPS.ini) into the folder that contains `SkyrimSE.exe`.
2. Start the game as usual.
3. `SkyrimFPS.log` appears in the same folder and should contain a line starting with `ACTIVE`.

To uninstall, delete `dinput8.dll`, `SkyrimFPS.ini` and `SkyrimFPS.log`.

## Settings

`SkyrimFPS.ini` is read when the game starts.

| Setting | Default | Meaning |
|---|---|---|
| `FPSLimit` | `120` | Highest frame rate. `0` = no limit (not recommended). |
| `VSync` | `0` | `0` = off, `1` = keep the game's own VSync setting. |

## How it works

Skyrim always runs at least one full physics step per frame. That step is fixed at 1/60 s, so at 120 FPS physics runs twice as fast.

The game imports one function from `dinput8.dll`, so Windows loads this DLL from the game folder and it passes the calls on to the real one. In memory, it then:

- sets the physics step to the real length of each frame, just before the game uses it
- turns off the game's built-in limiter (about 61 FPS) and VSync
- applies its own frame limiter
- uses the desktop refresh rate in exclusive fullscreen, where the game would otherwise pick about 60 Hz

No game files are changed. Settings and code are found by name and pattern rather than fixed addresses. If anything does not match, for example after a game update, the DLL writes `DISABLED` to the log and leaves the frame rate alone.

## Known limits

- Only physics is corrected. Other things tied to the frame rate, such as some menu or camera speeds, may still feel different.
- It cannot be used with another mod that also ships as `dinput8.dll`.

## Reporting a bug

Set `FPSLimit=60`, restart and try again. If the problem is still there, the high frame rate is probably not the cause. Include what happened, whether it also happens at 60, and `SkyrimFPS.log`. The log is replaced on each launch, so copy it first.

## Build

Needs the Visual Studio 2022 C++ build tools.

```powershell
powershell -ExecutionPolicy Bypass -File build.ps1
```

Tests:

```powershell
# Runs the game's own physics timing code from your SkyrimSE.exe, without starting the game
.\build\image_test.exe "<path to>\SkyrimSE.exe"

# Runs a small stand-in game with and without the DLL (parts: limits, stats, unknown)
powershell -ExecutionPolicy Bypass -File test\live_test.ps1 -Part limits
```

This is an unofficial fan project, not affiliated with Bethesda.
