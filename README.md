<div align="center">

# DUNGEON MASTER

## Screenshots

### Main Interface
![DUNGEON MASTER Main Interface](screenshots/main-interface.png)

### Preset Vault
![Preset Vault](screenshots/preset-vault.png)

### Dark Dungeon Synthesizer · Medieval Instrument · VST3

*A haunted instrument for forgotten kingdoms, ruined cathedrals and tapes that should never have been played.*

[![C++17](https://img.shields.io/badge/C%2B%2B-17-00599C?style=flat-square&logo=cplusplus)](https://isocpp.org/)
[![JUCE 8](https://img.shields.io/badge/Framework-JUCE%208-222222?style=flat-square)](https://juce.com/)
[![CMake](https://img.shields.io/badge/Build-CMake-064F8C?style=flat-square&logo=cmake)](https://cmake.org/)
[![Format](https://img.shields.io/badge/Plugin-VST3%20%7C%20Standalone-8A6D3B?style=flat-square)](https://www.steinberg.net/developers/)

</div>

---

## About

**DUNGEON MASTER** is a dark hybrid synthesizer and medieval-inspired instrument built with **C++17**, **JUCE 8** and **CMake**.

Its sound world moves between early-1990s dungeon synth, haunted keyboards, medieval folk instruments, dark ambient textures and degraded cassette recordings.

The project combines a multi-engine synthesizer, a collection of signature sound-design engines, a factory preset library and embedded sample/impulse-response assets.

## Sound engines

### Three independent oscillators

Each oscillator can use one of nine sound-generation approaches:

- Analog
- Wavetable
- Sample playback
- FM
- Additive
- Noise
- Granular
- Plucked-string modeling
- Medieval wind modeling

### Five global sound modes

- **Ancient Analog** — warm, vintage synthesizer character.
- **Haunted Digital** — cold and uncanny digital tones.
- **Medieval Texture** — acoustic-inspired medieval colors.
- **Degraded Tape** — unstable, worn cassette character.
- **Old Keyboard** — inexpensive early-digital-keyboard character.

### Five signature engines

| Engine | Character |
|---|---|
| **RUINS** | Digital degradation, bit reduction, sample-rate reduction and saturation |
| **CATHEDRAL** | Large stone spaces, diffusion, resonances and convolution IRs |
| **TAPE CORRUPTION** | Wow, flutter, hiss, crackle, dropouts and tape-stop behavior |
| **FROST** | Cold resonances, frozen modulation and glacial textures |
| **FORGOTTEN GENERATOR** | Procedural dark-preset generation with controls and parameter locks |

## Factory presets

The repository contains **90 factory preset files** across five sound collections:

1. Forgotten Darkness
2. Medieval Kingdom
3. Ancient Fantasy
4. Experimental & Extremes
5. Old-School Aggressive

The presets are stored in `Presets/` and use the project's `.abyssal` preset format.

## Included sound library

- 20 WAV source samples in `Assets/Samples/`
- 3 convolution impulse responses in `Assets/IRs/`
- Background artwork in `Assets/Images/`
- 13 rendered audio examples in `Demo_Audio/`

The sample and IR assets are referenced by the CMake project and embedded into the plugin build.

## Interface

The interface follows a dark medieval visual direction: aged gold details, deep red accents, atmospheric artwork and a playable on-screen keyboard.

## Build from source

### Requirements

- Windows 10/11 x64 (the supplied build instructions target Windows)
- CMake 3.22 or newer
- A C++17 compiler
- Ninja or Visual Studio 2022
- JUCE 8 (included under `third_party/JUCE`)

### Configure and build with Ninja

Open PowerShell in the repository root:

```powershell
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
```

If CMake cannot locate your compiler, install Visual Studio 2022 with the **Desktop development with C++** workload, or install MinGW-w64 and configure `CMAKE_C_COMPILER` and `CMAKE_CXX_COMPILER` explicitly.

### Build outputs

The CMake target is `DUNGEON_MASTER`. Expected output locations:

```text
build/
└── DUNGEON_MASTER_artefacts/
    └── Release/
        ├── Standalone/
        │   └── DUNGEON MASTER.exe
        └── VST3/
            └── DUNGEON MASTER.vst3/
```

The test target is named `abyssal_tests` for historical reasons:

```powershell
.\build\abyssal_tests_artefacts\Release\abyssal_tests.exe
```

The test program accepts an optional output directory for rendered demo files:

```powershell
.\build\abyssal_tests_artefacts\Release\abyssal_tests.exe Demo_Audio
```

> Build output paths can vary by generator, platform and configuration. The `build/` directory is generated locally and is intentionally not tracked by Git.

## Installing the VST3

After a successful build, copy the complete bundle:

```text
build\DUNGEON_MASTER_artefacts\Release\VST3\DUNGEON MASTER.vst3
```

to the system VST3 folder:

```text
C:\Program Files\Common Files\VST3\
```

Then rescan plugins in your DAW.

## Repository layout

```text
.
├── Assets/
│   ├── Images/
│   ├── IRs/
│   └── Samples/
├── Demo_Audio/
├── Presets/
├── scripts/
├── Source/
│   ├── DSP/
│   ├── Parameters/
│   ├── Presets/
│   └── UI/
├── Tests/
├── third_party/
│   └── JUCE/
├── CMakeLists.txt
├── INSTALL.md
└── README.md
```

## Development notes

- The plugin's CMake target is `DUNGEON_MASTER`.
- Some internal source files and preset extensions retain the historical `Abyssal` naming. This does not change the displayed product name.
- `build/` and compiler-generated files should not be committed.
- The two Python generation scripts now resolve the project root relative to their own location rather than relying on a developer-specific absolute Windows path.

## Third-party notices and licensing

JUCE is included under `third_party/JUCE/`; see its `LICENSE.md` and accompanying notices for the applicable JUCE licensing terms.

**The license for DUNGEON MASTER's own source code and assets has not been specified in the supplied project.** No project-level open-source license has been added. Before accepting external contributions or granting reuse, choose and add an explicit license.

---

<div align="center">

**DUNGEON MASTER**  
*An instrument for the kingdoms that time forgot.*

</div>
