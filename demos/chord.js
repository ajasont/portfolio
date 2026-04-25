const KEY_NAMES = ['C','C#','D','D#','E','F','F#','G','G#','A','A#','B'];

const CHORD_TYPES = {
  'Major':        [0, 4, 7],
  'Minor':        [0, 3, 7],
  'Diminished':   [0, 3, 6],
  'Augmented':    [0, 4, 8],
  'Major 7':      [0, 4, 7, 11],
  'Minor 7':      [0, 3, 7, 10],
  'Dominant 7':   [0, 4, 7, 10],
  'Sus2':         [0, 2, 7],
  'Sus4':         [0, 5, 7],
  'Add9':         [0, 4, 7, 14],  // 14 = major 9th above octave (intentional voicing)
  'Dim 7':        [0, 3, 6, 9],
  'Half-Dim 7':   [0, 3, 6, 10],
};

const CHORD_NAMES = Object.keys(CHORD_TYPES);

function getChordNotes(rootName, chordTypeName) {
  const rootIdx = KEY_NAMES.indexOf(rootName);
  const intervals = CHORD_TYPES[chordTypeName];
  if (rootIdx === -1 || !intervals) return [];
  return intervals.map(i => KEY_NAMES[(rootIdx + i) % 12]);
}
