#pragma once

#include <algorithm>
#include <map>
#include <vector>

// Pure music-theory helpers: no JUCE dependencies, no allocations on hot
// paths beyond small vectors, fully unit-testable.
namespace chords
{
struct ChordType
{
    const char* name;    // short label for the UI grid
    const char* suffix;  // suffix appended to the root note name, e.g. "m7"
    std::vector<int> intervals;
};

inline const std::vector<ChordType>& types()
{
    static const std::vector<ChordType> list {
        { "Maj",   "",        { 0, 4, 7 } },
        { "Min",   "m",       { 0, 3, 7 } },
        { "Sus2",  "sus2",    { 0, 2, 7 } },
        { "Sus4",  "sus4",    { 0, 5, 7 } },
        { "5",     "5",       { 0, 7 } },
        { "6",     "6",       { 0, 4, 7, 9 } },
        { "m6",    "m6",      { 0, 3, 7, 9 } },
        { "7",     "7",       { 0, 4, 7, 10 } },
        { "Maj7",  "maj7",    { 0, 4, 7, 11 } },
        { "m7",    "m7",      { 0, 3, 7, 10 } },
        { "9",     "9",       { 0, 4, 7, 10, 14 } },
        { "Maj9",  "maj9",    { 0, 4, 7, 11, 14 } },
        { "m9",    "m9",      { 0, 3, 7, 10, 14 } },
        { "Add9",  "add9",    { 0, 4, 7, 14 } },
        { "mAdd9", "m(add9)", { 0, 3, 7, 14 } },
        { "Dim",   "dim",     { 0, 3, 6 } },
        { "Dim7",  "dim7",    { 0, 3, 6, 9 } },
        { "Aug",   "aug",     { 0, 4, 8 } },
    };
    return list;
}

inline const char* noteName (int midiNote)
{
    static const char* names[] = { "C", "C#", "D", "D#", "E", "F",
                                   "F#", "G", "G#", "A", "A#", "B" };
    return names[((midiNote % 12) + 12) % 12];
}

// Absolute MIDI notes for a fixed chord type built on rootNote.
// The first element is always the chord root.
inline std::vector<int> build (int rootNote, int typeIndex)
{
    const auto& all = types();
    const auto& type = all[(size_t) std::clamp (typeIndex, 0, (int) all.size() - 1)];

    std::vector<int> notes;
    notes.reserve (type.intervals.size());
    for (int interval : type.intervals)
        notes.push_back (rootNote + interval);
    return notes;
}

// Diatonic chord for the played note within a key: the note is snapped down
// to the nearest scale degree and thirds are stacked from the scale, so every
// key always yields a chord that fits the chosen key/scale.
inline std::vector<int> buildDiatonic (int note, int keyRoot, bool minorScale, bool sevenths)
{
    static const int majorScale[7] = { 0, 2, 4, 5, 7, 9, 11 };
    static const int minorScale_[7] = { 0, 2, 3, 5, 7, 8, 10 };
    const int* scale = minorScale ? minorScale_ : majorScale;

    const int rel = (((note - keyRoot) % 12) + 12) % 12;
    int degree = 0;
    for (int i = 0; i < 7; ++i)
        if (scale[i] <= rel)
            degree = i;

    const int root = note - (rel - scale[degree]);
    auto stepUp = [&] (int steps)
    {
        const int idx = (degree + steps) % 7;
        int semis = scale[idx] - scale[degree];
        if (idx < degree)
            semis += 12;
        return semis;
    };

    std::vector<int> notes { root, root + stepUp (2), root + stepUp (4) };
    if (sevenths)
        notes.push_back (root + stepUp (6));
    return notes;
}

// Display suffix for an interval set (relative to the chord root).
// Covers every set this plugin can generate; unknown sets fall back to "".
inline const char* suffixForIntervals (std::vector<int> intervals)
{
    static const std::map<std::vector<int>, const char*> lookup = []
    {
        std::map<std::vector<int>, const char*> m;
        for (const auto& t : types())
            m[t.intervals] = t.suffix;
        m[{ 0, 3, 6, 10 }] = "m7♭5";  // half-diminished, only from scale lock
        return m;
    }();

    std::sort (intervals.begin(), intervals.end());
    intervals.erase (std::unique (intervals.begin(), intervals.end()), intervals.end());

    const auto it = lookup.find (intervals);
    return it != lookup.end() ? it->second : "";
}
} // namespace chords
