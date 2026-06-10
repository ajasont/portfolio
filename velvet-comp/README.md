# Velvet Comp

A smooth, soft-knee stereo compressor plugin for **Logic Pro** (Audio Unit), built with [JUCE](https://juce.com). Also builds as VST3 and a standalone app.

The UI is deliberately minimal: a dark charcoal panel with amber accents, one big **Threshold** knob (the control you'll touch most), a row of six supporting knobs, and a live gain-reduction meter. Drag knobs to adjust, double-click a value to type it.

## Controls

| Control       | Range            | What it does                                              |
| ------------- | ---------------- | --------------------------------------------------------- |
| **Threshold** | −60 … 0 dB       | Level where compression kicks in — the big knob, set it by ear |
| **Ratio**     | 1:1 … 20:1       | How hard the signal is squeezed above the threshold       |
| **Attack**    | 0.1 … 100 ms     | How fast the compressor grabs                              |
| **Release**   | 10 … 1000 ms     | How fast it lets go                                        |
| **Knee**      | 0 … 18 dB        | Softens the transition into compression (0 = hard knee)   |
| **Makeup**    | 0 … 24 dB        | Brings the level back up after compression                |
| **Mix**       | 0 … 100 %        | Dry/wet blend for parallel ("New York") compression       |

The **GR** meter on the right shows live gain reduction in dB.

## Building for Logic Pro (macOS)

Requirements: macOS, Xcode command-line tools (`xcode-select --install`), and [CMake](https://cmake.org) ≥ 3.22 (`brew install cmake`).

```sh
cd velvet-comp
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
```

The first configure downloads JUCE automatically. After the build, the AU component is **copied automatically** to `~/Library/Audio/Plug-Ins/Components/Velvet Comp.component`.

Then:

1. Verify the plugin passes Apple's validation:
   ```sh
   auval -v aufx Vcmp Ajsn
   ```
2. Restart Logic Pro (it scans for new Audio Units on launch — if it doesn't appear, open **Logic Pro → Settings → Plug-in Manager** and reset & rescan).
3. Insert it on any channel strip under **Audio Units → AJason → Velvet Comp**.

## Project layout

```
velvet-comp/
├── CMakeLists.txt              # JUCE build: AU + VST3 + Standalone
├── Source/
│   ├── CompressorEngine.h      # DSP core — plain C++, no JUCE dependency
│   ├── PluginProcessor.{h,cpp} # Parameters, state, audio callback
│   ├── PluginEditor.{h,cpp}    # UI layout + gain-reduction meter
│   └── VelvetLookAndFeel.h     # Custom knob/meter drawing, color palette
└── tests/
    └── test_engine.cpp         # Unit tests for the DSP (run anywhere)
```

## Running the DSP tests

The compressor engine has no JUCE dependency, so the tests build with just a compiler:

```sh
g++ -std=c++17 -O2 tests/test_engine.cpp -o velvet_tests && ./velvet_tests
```

Or via CMake: `cmake -B build -DVELVET_BUILD_TESTS=ON -DVELVET_BUILD_PLUGIN=OFF && cmake --build build && ctest --test-dir build`.

## How the DSP works

- **Detector:** stereo-linked peak detection (max of |L|, |R|).
- **Gain computer:** classic soft-knee curve in the log domain — below the knee no change, above it `slope = 1/ratio − 1`, with a quadratic blend across the knee width.
- **Ballistics:** the gain reduction is smoothed with separate one-pole attack/release coefficients in dB, which sounds far more natural than smoothing linear gain.
- **Mix:** the dry path stays untouched (makeup applies to the wet path only), so parallel compression behaves the way you'd expect.
