# DUNGEON MASTER — Build & Installation

## Windows VST3 installation

After a successful Release build, the VST3 bundle is expected at:

```text
build\DUNGEON_MASTER_artefacts\Release\VST3\DUNGEON MASTER.vst3
```

Copy the **entire `.vst3` bundle folder** into:

```text
C:\Program Files\Common Files\VST3\
```

Rescan plugins in your DAW and load **DUNGEON MASTER** as an instrument.

The Standalone build is expected at:

```text
build\DUNGEON_MASTER_artefacts\Release\Standalone\DUNGEON MASTER.exe
```

## Build prerequisites

- CMake 3.22+
- C++17 compiler
- Ninja or Visual Studio 2022
- JUCE 8 (included in `third_party/JUCE`)

## Configure and compile

From the repository root in PowerShell:

```powershell
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
```

For Visual Studio 2022, use:

```powershell
cmake -S . -B build -G "Visual Studio 17 2022" -A x64
cmake --build build --config Release
```

## Run tests

```powershell
.\build\abyssal_tests_artefacts\Release\abyssal_tests.exe
```

Optionally provide an output directory for generated audio examples:

```powershell
.\build\abyssal_tests_artefacts\Release\abyssal_tests.exe Demo_Audio
```

## Presets and assets

- Factory presets: `Presets/`
- Embedded samples: `Assets/Samples/`
- Convolution impulse responses: `Assets/IRs/`
- UI artwork: `Assets/Images/`
- Rendered examples: `Demo_Audio/`

The sample and IR assets are included in the plugin through the `AbyssalAssets` JUCE BinaryData target.

## Clean rebuild

If old and new plugin builds are mixed, close your DAW and remove the generated `build/` directory. Then configure and build again using the commands above.

Do not delete `Source/`, `Assets/`, `Presets/` or `third_party/JUCE/` when cleaning a build.
