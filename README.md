# Simul-Effect 500

Simul-Effect 500 is an independent JUCE/CMake VST3 effect plugin inspired by the workflow and public parameter descriptions of the vintage Yamaha FX500 Simul-Effect Processor. It does not use Yamaha logos, ROM data, manual artwork, trade dress, or scanned assets.

The plugin is currently a first-pass recreation. Factory programs 1-60 are implemented from the scanned manual appendix using OCR-assisted transcription. Program 40, `Soft Focus`, keeps the supplied exact appendix values as the reference preset.

## Build

Requirements:

- CMake 3.22 or newer
- A C++17 compiler
- Git, so CMake can fetch JUCE when `JUCE_DIR` is not supplied

Configure and build:

```sh
cmake -B build -G Ninja
cmake --build build --config Release
```

Use an existing JUCE checkout:

```sh
cmake -B build -G Ninja -DJUCE_DIR=/path/to/JUCE
cmake --build build --config Release
```

macOS universal binary:

```sh
cmake -B build -DCMAKE_OSX_ARCHITECTURES="arm64;x86_64"
cmake --build build --config Release
```

Windows Visual Studio:

```bat
cmake -B build -G "Visual Studio 17 2022" -A x64
cmake --build build --config Release
```

WSL2 authoring, Windows VST3 build:

```sh
tools/build_windows_from_wsl.sh v0.1.0
```

This mirrors the repo into `%LOCALAPPDATA%\SimulEffect500\source`, configures a Windows x64 Visual Studio 2022 build, runs the test target, packages the VST3, and copies the release ZIP back to `dist/`. Windows prerequisites are CMake in `PATH` and Visual Studio 2022 or Build Tools 2022 with the Desktop development with C++ workload.

The primary output format is VST3. JUCE writes plugin artifacts under the build tree, typically below `build/SimulEffect500_artefacts/VST3/` for single-config generators or `build/SimulEffect500_artefacts/Release/VST3/` for Visual Studio and other multi-config generators.

Optional standalone build:

```sh
cmake -B build -DSE500_BUILD_STANDALONE=ON
cmake --build build --config Release
```

Tests:

```sh
cmake -B build -DSE500_BUILD_TESTS=ON
cmake --build build --target SimulEffect500Tests
ctest --test-dir build --output-on-failure
```

If `pluginval` is installed, validate the built VST3 manually:

```sh
pluginval --strictness-level 8 build/SimulEffect500_artefacts/Release/VST3/Simul-Effect\ 500.vst3
```

## Implemented

- VST3 effect target using modern JUCE CMake and `juce_add_plugin`.
- FX500-style fixed chain: Compressor -> Distortion -> EQ -> Modulation/Reverb-Delay, with reversible final stage order.
- Per-stage bypass switches for COMP, DIST, EQ, MOD, and REV.
- Mono front-end option, modern stereo-safe option, master dry/wet, input/output trim, host bypass parameter, and optional vintage noise/16-bit color.
- Compressor, period-harsh distortion, three-band EQ, Chorus/Flanger/Symphonic/Tremolo modulation, delay/echo/early-reflection/reverb combination algorithms.
- Program 0 initial data, OCR-assisted factory program slots 1-60, user slots 61-90, MIDI program change selection, and two controller assignment fields.
- Front-panel-inspired view and modern editor tabs.

## Current Limits

- The official manual PDF is scanned. Programs 1-60 are now transcribed into structured source with OCR best-effort cleanup and range validation; Program 40 is the strongest exact reference because its values were supplied separately and visually verified.
- Authentic 44.1 kHz mode currently applies 44.1 kHz-style converter/filter coloration. Full internal resampling is reserved for a later pass.
- User bank JSON import/export is implemented in code, but the UI only exposes basic store/recall behavior in this first pass.
