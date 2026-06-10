# Chordsmith — MIDI Chord Generator for Logic Pro

Play single keys, get full chords. Chordsmith is a **MIDI FX Audio Unit**
(`kAudioUnitType_MIDIProcessor`) built with [JUCE](https://juce.com), designed
to sit in Logic Pro's MIDI FX slot in front of any software instrument.

![Plugin type](https://img.shields.io/badge/format-AU%20MIDI%20FX-7c5cff)
![Platform](https://img.shields.io/badge/platform-macOS-4da6ff)

## Features

- **18 chord types** — major, minor, sus2/4, power, 6ths, 7ths, 9ths,
  diminished, augmented — selectable from a one-click grid
- **Scale Lock (smart mode)** — pick a key and scale and every white-or-black
  key you play becomes the correct diatonic chord (with optional 7ths), so
  progressions are always in key
- **Inversions** (root, 1st, 2nd, 3rd) and **octave shift** (±2)
- **Bass note** — doubles the chord root an octave down for instant low end
- **Strum** (0–120 ms) — rolls the chord like a guitarist instead of a block hit
- **Humanize** — randomizes per-note velocity for a natural feel
- **Live chord readout** and an on-screen keyboard showing the exact notes
  being generated

The MIDI engine is fully polyphonic and reference-counted: overlapping chords
that share notes never cut each other off, releasing a key cancels any of its
still-queued strum notes, and `All Notes Off` messages clean up everything.

## Building (macOS)

Requirements: macOS, Xcode (with command-line tools), CMake ≥ 3.22.

```sh
cd midi-chord-generator
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
```

JUCE is fetched automatically on first configure. The build copies
`Chordsmith.component` into `~/Library/Audio/Plug-Ins/Components/` for you
(`COPY_PLUGIN_AFTER_BUILD`). You can verify the plugin passes Apple's Audio
Unit validation with:

```sh
auval -v aumi Chsm AjTa
```

A GitHub Actions workflow (`.github/workflows/build-plugin.yml`) also builds
the AU on every push and uploads it as a downloadable artifact, so you can
grab a built `Chordsmith.component` from the Actions tab without a local
toolchain. Unzip it into `~/Library/Audio/Plug-Ins/Components/`.

> **Note on unsigned builds:** the CI artifact is not code-signed. If macOS
> quarantines it, clear the flag after copying:
> `xattr -dr com.apple.quarantine ~/Library/Audio/Plug-Ins/Components/Chordsmith.component`

## Using it in Logic Pro

1. Copy/build the plugin, then restart Logic Pro (or run
   `killall -9 AudioComponentRegistrar` first to force a plugin rescan).
2. Create a **Software Instrument** track and pick any instrument.
3. Click the **MIDI FX** slot (directly *above* the instrument slot in the
   channel strip) and choose **Audio Units → AJT Audio → Chordsmith**.
4. Play single notes — the instrument receives full chords.

### Quick tour

| Control | What it does |
| --- | --- |
| Chord grid | Picks the fixed chord type built on every key you play |
| Scale Lock | Ignores the grid; builds the diatonic chord for the chosen key/scale |
| 7ths | Adds diatonic 7ths in Scale Lock mode |
| Inversion | Moves the lowest chord tones up an octave |
| Octave | Transposes the generated chord ±2 octaves |
| Bass Note | Adds the chord root one octave below |
| Strum | Spreads the chord notes out in time (ms per note) |
| Humanize | Random velocity variation per note (%) |

All settings are saved with your Logic project and are fully automatable.

## Development on Linux/Windows

The CMake project also produces a **Standalone** app on any platform, which is
useful for UI work and debugging the MIDI engine without a Mac. The AU format
is simply skipped on non-Apple platforms.

## Project layout

```
midi-chord-generator/
├── CMakeLists.txt          # JUCE CMake project (AU MIDI FX + Standalone)
└── Source/
    ├── ChordEngine.h       # Pure music theory: chord tables, diatonic logic
    ├── PluginProcessor.*   # Real-time MIDI processing, parameters, state
    ├── PluginEditor.*      # UI layout and interaction
    └── LookAndFeel.h       # Dark theme, gradient knobs, pill toggles
```
