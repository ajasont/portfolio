# Portfolio Implementation Plan

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:subagent-driven-development (recommended) or superpowers:executing-plans to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:** Build a single-page portfolio that demonstrates HTML5, CSS3, and JavaScript proficiency by embedding three live interactive demos directly on the page.

**Architecture:** A static site — one `index.html`, one `style.css`, and two small JS demo files. Each of the three sections has a left description column and a right live demo column. The page layout itself (CSS Grid, custom properties, smooth scroll) demonstrates CSS craft before anything is interacted with. Zero JS frameworks; zero build steps.

**Tech Stack:** HTML5, CSS3, vanilla JavaScript, Google Fonts (Inter, Playfair Display)

---

### Task 1: Initialize Project

**Files:**
- Create: `portfolio/index.html`
- Create: `portfolio/style.css`
- Create: `portfolio/demos/chord.js`
- Create: `portfolio/demos/facts.js`
- Create: `portfolio/.gitignore`

- [ ] **Step 1: Verify the directory exists**

```bash
ls ~/Documents/Coding/portfolio/
```
Expected: `demos/` and `docs/` directories present.

- [ ] **Step 2: Create .gitignore**

Create `portfolio/.gitignore`:
```
.DS_Store
*.log
```

- [ ] **Step 3: Create empty placeholder files**

Create `portfolio/index.html` with just a comment:
```html
<!-- portfolio -->
```

Create `portfolio/style.css` with just a comment:
```css
/* portfolio styles */
```

Create `portfolio/demos/chord.js` with just a comment:
```js
// chord generator logic
```

Create `portfolio/demos/facts.js` with just a comment:
```js
// black culture facts data
```

- [ ] **Step 4: Initialize git and make first commit**

```bash
cd ~/Documents/Coding/portfolio
git init
git add .
git commit -m "chore: init portfolio project"
```

---

### Task 2: CSS Foundation

**Files:**
- Modify: `portfolio/style.css`

- [ ] **Step 1: Write the CSS foundation**

Replace the contents of `portfolio/style.css` with:

```css
/* ── Custom Properties ── */
:root {
  --bg:        #F8F7F4;
  --surface:   #FFFFFF;
  --text:      #111111;
  --text-soft: #555555;
  --border:    #E0DDD8;

  --accent-css:    #C84B31;  /* bold red for CSS section */
  --accent-js:     #2563EB;  /* blue for JS section */
  --accent-html:   #5E7A5A;  /* sage for HTML5 section */

  --font-sans: 'Inter', system-ui, sans-serif;
  --font-serif: 'Playfair Display', Georgia, serif;

  --nav-h: 56px;
  --section-pad: clamp(4rem, 8vw, 7rem);
  --col-gap: clamp(2rem, 5vw, 5rem);
}

/* ── Reset ── */
*, *::before, *::after { box-sizing: border-box; margin: 0; padding: 0; }
img, svg { display: block; max-width: 100%; }
button { font: inherit; cursor: pointer; border: none; background: none; }
a { color: inherit; text-decoration: none; }
ul { list-style: none; }

/* ── Base ── */
html { scroll-behavior: smooth; }

body {
  background: var(--bg);
  color: var(--text);
  font-family: var(--font-sans);
  font-size: 16px;
  line-height: 1.6;
  -webkit-font-smoothing: antialiased;
}

/* ── Sticky Nav ── */
nav {
  position: sticky;
  top: 0;
  z-index: 100;
  height: var(--nav-h);
  background: var(--bg);
  border-bottom: 1px solid var(--border);
  display: flex;
  align-items: center;
  justify-content: space-between;
  padding: 0 clamp(1.5rem, 5vw, 4rem);
}

.nav-name {
  font-weight: 600;
  font-size: 0.9rem;
  letter-spacing: 0.04em;
  text-transform: uppercase;
}

nav ul {
  display: flex;
  gap: 2rem;
}

nav ul li a {
  font-size: 0.85rem;
  font-weight: 500;
  color: var(--text-soft);
  transition: color 0.2s;
}

nav ul li a:hover { color: var(--text); }

/* ── Demo Section Layout ── */
.demo-section {
  display: grid;
  grid-template-columns: 1fr 1fr;
  gap: var(--col-gap);
  align-items: center;
  padding: var(--section-pad) clamp(1.5rem, 5vw, 4rem);
  border-bottom: 1px solid var(--border);
  min-height: calc(100vh - var(--nav-h));
}

.demo-info {
  display: flex;
  flex-direction: column;
  gap: 1rem;
  max-width: 420px;
}

.demo-label {
  font-size: 0.7rem;
  font-weight: 600;
  letter-spacing: 0.1em;
  text-transform: uppercase;
  color: var(--text-soft);
}

.demo-info h2 {
  font-family: var(--font-serif);
  font-size: clamp(1.8rem, 3.5vw, 2.8rem);
  line-height: 1.15;
  font-weight: 700;
}

.demo-info p {
  font-size: 0.95rem;
  color: var(--text-soft);
  line-height: 1.7;
}

.demo-stage {
  background: var(--surface);
  border: 1px solid var(--border);
  border-radius: 12px;
  padding: 2rem;
  min-height: 280px;
  display: flex;
  flex-direction: column;
  justify-content: center;
}

/* ── Mobile ── */
@media (max-width: 768px) {
  .demo-section {
    grid-template-columns: 1fr;
    min-height: auto;
    padding-top: 3rem;
    padding-bottom: 3rem;
  }
  .demo-info { max-width: 100%; }
}
```

- [ ] **Step 2: Commit**

```bash
cd ~/Documents/Coding/portfolio
git add style.css
git commit -m "feat: add CSS foundation — custom properties, reset, layout system"
```

---

### Task 3: HTML Shell + Nav

**Files:**
- Modify: `portfolio/index.html`

- [ ] **Step 1: Write the HTML shell**

Replace `portfolio/index.html` with:

```html
<!DOCTYPE html>
<html lang="en">
<head>
  <meta charset="UTF-8" />
  <meta name="viewport" content="width=device-width, initial-scale=1.0" />
  <title>Jason Lee — HTML, CSS & JS</title>
  <link rel="preconnect" href="https://fonts.googleapis.com" />
  <link rel="preconnect" href="https://fonts.gstatic.com" crossorigin />
  <link href="https://fonts.googleapis.com/css2?family=Inter:wght@300;400;500;600&family=Playfair+Display:wght@400;700&display=swap" rel="stylesheet" />
  <link rel="stylesheet" href="style.css" />
  <script src="demos/chord.js"></script>
  <script src="demos/facts.js"></script>
</head>
<body>

  <nav>
    <span class="nav-name">Jason Lee</span>
    <ul>
      <li><a href="#css">CSS</a></li>
      <li><a href="#chords">JavaScript</a></li>
      <li><a href="#facts">HTML5</a></li>
    </ul>
  </nav>

  <main>

    <section class="demo-section" id="css">
      <div class="demo-info">
        <span class="demo-label">CSS 3</span>
        <h2>Animations &amp; Layout</h2>
        <p>Pure CSS animation using <code>@keyframes</code> and custom properties — no JavaScript required. Hover the cards below to see transitions built with <code>:hover</code>, <code>transform</code>, and CSS variables.</p>
      </div>
      <div class="demo-stage" id="css-stage">
        <!-- CSS demo — Task 4 -->
      </div>
    </section>

    <section class="demo-section" id="chords">
      <div class="demo-info">
        <span class="demo-label">JavaScript</span>
        <h2>Chord Generator</h2>
        <p>Pick a root note and chord type. JavaScript computes the intervals and renders each note as a labeled block. Built from a Logic Pro Scripter plugin I wrote — ported to the browser.</p>
      </div>
      <div class="demo-stage" id="chord-stage">
        <!-- Chord demo — Task 5 -->
      </div>
    </section>

    <section class="demo-section" id="facts">
      <div class="demo-info">
        <span class="demo-label">HTML 5</span>
        <h2>Black Culture Facts</h2>
        <p>Semantic HTML5 — <code>&lt;article&gt;</code>, <code>&lt;figure&gt;</code>, <code>&lt;blockquote&gt;</code>, and <code>&lt;details&gt;</code> — with accessible markup and intentional typography. Each fact is drawn at random from a curated dataset.</p>
      </div>
      <div class="demo-stage" id="facts-stage">
        <!-- Facts demo — Task 6 -->
      </div>
    </section>

  </main>

</body>
</html>
```

- [ ] **Step 2: Open in browser and verify**

Open `portfolio/index.html` in a browser. Expected:
- Sticky nav visible with three links
- Three section shells render with correct titles and description text
- Page scrolls smoothly to each section when nav links are clicked
- Layout is two-column on desktop, single-column if browser window is narrow

- [ ] **Step 3: Commit**

```bash
cd ~/Documents/Coding/portfolio
git add index.html
git commit -m "feat: add HTML shell with nav and three section wrappers"
```

---

### Task 4: Section 1 — CSS Showcase Demo

**Files:**
- Modify: `portfolio/index.html` (inside `#css-stage`)
- Modify: `portfolio/style.css`

- [ ] **Step 1: Add the CSS demo markup**

Replace the `<!-- CSS demo — Task 4 -->` comment inside `<div class="demo-stage" id="css-stage">` with:

```html
<div class="word-cycle-wrap">
  <p class="word-cycle-prefix">Design that is</p>
  <div class="word-cycle">
    <span>Intentional.</span>
    <span>Expressive.</span>
    <span>Crafted.</span>
  </div>
</div>

<div class="css-cards">
  <div class="css-card" style="--card-accent: var(--accent-css);">
    <span class="css-card-icon">✦</span>
    <h3>Custom Properties</h3>
    <p>Theming with CSS variables</p>
  </div>
  <div class="css-card" style="--card-accent: var(--accent-js);">
    <span class="css-card-icon">◈</span>
    <h3>Grid Layout</h3>
    <p>Two-column responsive design</p>
  </div>
  <div class="css-card" style="--card-accent: var(--accent-html);">
    <span class="css-card-icon">◎</span>
    <h3>Transitions</h3>
    <p>Smooth hover interactions</p>
  </div>
</div>
```

- [ ] **Step 2: Add CSS for the word-cycle animation**

Append to `portfolio/style.css`:

```css
/* ── Section 1: CSS Showcase ── */
.word-cycle-wrap {
  margin-bottom: 2rem;
}

.word-cycle-prefix {
  font-size: 0.8rem;
  font-weight: 500;
  letter-spacing: 0.08em;
  text-transform: uppercase;
  color: var(--text-soft);
  margin-bottom: 0.25rem;
}

.word-cycle {
  position: relative;
  height: 2.8rem;
  overflow: hidden;
}

.word-cycle span {
  position: absolute;
  left: 0;
  font-family: var(--font-serif);
  font-size: clamp(1.5rem, 3vw, 2.2rem);
  font-weight: 700;
  color: var(--accent-css);
  opacity: 0;
  transform: translateY(12px);
  animation: word-in-out 9s infinite;
}

.word-cycle span:nth-child(1) { animation-delay: 0s; }
.word-cycle span:nth-child(2) { animation-delay: 3s; }
.word-cycle span:nth-child(3) { animation-delay: 6s; }

@keyframes word-in-out {
  0%   { opacity: 0; transform: translateY(12px); }
  8%   { opacity: 1; transform: translateY(0); }
  28%  { opacity: 1; transform: translateY(0); }
  36%  { opacity: 0; transform: translateY(-12px); }
  100% { opacity: 0; transform: translateY(-12px); }
}

/* ── CSS Cards ── */
.css-cards {
  display: grid;
  grid-template-columns: repeat(3, 1fr);
  gap: 0.75rem;
}

.css-card {
  border: 1px solid var(--border);
  border-radius: 8px;
  padding: 1rem;
  transition: transform 0.2s ease, border-color 0.2s ease, box-shadow 0.2s ease;
  cursor: default;
}

.css-card:hover {
  transform: translateY(-4px);
  border-color: var(--card-accent);
  box-shadow: 0 8px 24px rgba(0,0,0,0.06);
}

.css-card-icon {
  display: block;
  font-size: 1.2rem;
  color: var(--card-accent);
  margin-bottom: 0.5rem;
}

.css-card h3 {
  font-size: 0.8rem;
  font-weight: 600;
  margin-bottom: 0.25rem;
}

.css-card p {
  font-size: 0.7rem;
  color: var(--text-soft);
  line-height: 1.5;
}
```

- [ ] **Step 3: Open browser and verify**

Open `portfolio/index.html`. Expected:
- The word "Intentional." fades in on load, then fades out and "Expressive." fades in, cycling every 3 seconds
- Three cards render in a 3-column grid
- Hovering a card lifts it slightly and the border turns the card's accent color

- [ ] **Step 4: Commit**

```bash
cd ~/Documents/Coding/portfolio
git add index.html style.css
git commit -m "feat: add CSS showcase demo — word cycle animation and hover cards"
```

---

### Task 5: Section 2 — Chord Generator

**Files:**
- Modify: `portfolio/demos/chord.js`
- Modify: `portfolio/index.html` (inside `#chord-stage`)
- Modify: `portfolio/style.css`

- [ ] **Step 1: Write chord.js**

Replace `portfolio/demos/chord.js` with:

```js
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
  'Add9':         [0, 4, 7, 14],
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
```

- [ ] **Step 2: Test chord logic in browser console**

Open `portfolio/index.html` in the browser, open DevTools console (F12), and run:

```js
console.assert(JSON.stringify(getChordNotes('C', 'Major')) === '["C","E","G"]', 'C Major failed');
console.assert(JSON.stringify(getChordNotes('A', 'Minor')) === '["A","C","E"]', 'A Minor failed');
console.assert(JSON.stringify(getChordNotes('G', 'Dominant 7')) === '["G","B","D","F"]', 'G Dom7 failed');
console.log('chord logic tests passed');
```

Expected: "chord logic tests passed" with no assertion errors.

- [ ] **Step 3: Add chord UI markup**

Replace the `<!-- Chord demo — Task 5 -->` comment inside `<div class="demo-stage" id="chord-stage">` with:

```html
<div class="chord-controls">
  <div class="chord-select-group">
    <label for="root-select">Root</label>
    <select id="root-select"></select>
  </div>
  <div class="chord-select-group">
    <label for="type-select">Type</label>
    <select id="type-select"></select>
  </div>
  <button class="chord-btn" id="generate-btn">Generate</button>
</div>
<div class="chord-output" id="chord-output">
  <p class="chord-placeholder">Select a root and type, then hit Generate.</p>
</div>

<script>
  (function() {
    const rootSel = document.getElementById('root-select');
    const typeSel = document.getElementById('type-select');
    const output  = document.getElementById('chord-output');

    KEY_NAMES.forEach(n => {
      const o = document.createElement('option');
      o.value = o.textContent = n;
      rootSel.appendChild(o);
    });

    CHORD_NAMES.forEach(n => {
      const o = document.createElement('option');
      o.value = o.textContent = n;
      typeSel.appendChild(o);
    });

    document.getElementById('generate-btn').addEventListener('click', function() {
      const notes = getChordNotes(rootSel.value, typeSel.value);
      output.innerHTML = '';
      const label = document.createElement('p');
      label.className = 'chord-name-label';
      label.textContent = rootSel.value + ' ' + typeSel.value;
      output.appendChild(label);
      const blocks = document.createElement('div');
      blocks.className = 'chord-blocks';
      notes.forEach((note, i) => {
        const block = document.createElement('div');
        block.className = 'chord-block';
        block.style.setProperty('--block-delay', i * 0.06 + 's');
        block.textContent = note;
        blocks.appendChild(block);
      });
      output.appendChild(blocks);
    });
  })();
</script>
```

- [ ] **Step 4: Add chord CSS**

Append to `portfolio/style.css`:

```css
/* ── Section 2: Chord Generator ── */
.chord-controls {
  display: flex;
  align-items: flex-end;
  gap: 0.75rem;
  margin-bottom: 1.5rem;
  flex-wrap: wrap;
}

.chord-select-group {
  display: flex;
  flex-direction: column;
  gap: 0.3rem;
}

.chord-select-group label {
  font-size: 0.7rem;
  font-weight: 600;
  letter-spacing: 0.08em;
  text-transform: uppercase;
  color: var(--text-soft);
}

.chord-select-group select {
  font: inherit;
  font-size: 0.875rem;
  padding: 0.45rem 0.75rem;
  border: 1px solid var(--border);
  border-radius: 6px;
  background: var(--bg);
  color: var(--text);
  cursor: pointer;
  appearance: none;
  background-image: url("data:image/svg+xml,%3Csvg xmlns='http://www.w3.org/2000/svg' width='10' height='6'%3E%3Cpath d='M0 0l5 6 5-6z' fill='%23888'/%3E%3C/svg%3E");
  background-repeat: no-repeat;
  background-position: right 0.6rem center;
  padding-right: 2rem;
}

.chord-btn {
  padding: 0.5rem 1.25rem;
  background: var(--accent-js);
  color: #fff;
  border-radius: 6px;
  font-size: 0.875rem;
  font-weight: 600;
  transition: opacity 0.15s;
}

.chord-btn:hover { opacity: 0.85; }

.chord-output { min-height: 80px; }

.chord-placeholder {
  font-size: 0.85rem;
  color: var(--text-soft);
  font-style: italic;
}

.chord-name-label {
  font-size: 0.75rem;
  font-weight: 600;
  letter-spacing: 0.06em;
  text-transform: uppercase;
  color: var(--text-soft);
  margin-bottom: 0.75rem;
}

.chord-blocks {
  display: flex;
  gap: 0.5rem;
  flex-wrap: wrap;
}

.chord-block {
  background: var(--accent-js);
  color: #fff;
  border-radius: 6px;
  padding: 0.6rem 1rem;
  font-size: 0.95rem;
  font-weight: 600;
  animation: block-pop 0.25s ease both;
  animation-delay: var(--block-delay);
}

@keyframes block-pop {
  from { opacity: 0; transform: scale(0.8) translateY(6px); }
  to   { opacity: 1; transform: scale(1) translateY(0); }
}
```

- [ ] **Step 5: Open browser and verify**

Open `portfolio/index.html`. Expected:
- Root and Type dropdowns are populated
- Clicking Generate shows the chord name label and a row of animated blue note blocks
- C Major shows blocks: C, E, G
- A Minor shows blocks: A, C, E

- [ ] **Step 6: Commit**

```bash
cd ~/Documents/Coding/portfolio
git add index.html style.css demos/chord.js
git commit -m "feat: add chord generator demo — JS logic, selects, animated note blocks"
```

---

### Task 6: Section 3 — Black Culture Facts

**Files:**
- Modify: `portfolio/demos/facts.js`
- Modify: `portfolio/index.html` (inside `#facts-stage`)
- Modify: `portfolio/style.css`

- [ ] **Step 1: Write facts.js**

Replace `portfolio/demos/facts.js` with:

```js
const FACTS = [
  { cat: "Music",       text: "Kendrick Lamar became the first rapper to win the Pulitzer Prize for Music in 2018 for his album 'DAMN.' — recognized for its 'virtuosic song collection unified by its vernacular authenticity.'" },
  { cat: "Music",       text: "Miles Davis's 'Kind of Blue' (1959) is the best-selling jazz album of all time and fundamentally changed the language of jazz by introducing modal improvisation." },
  { cat: "Music",       text: "The Apollo Theater in Harlem launched the careers of Ella Fitzgerald, James Brown, Stevie Wonder, and Michael Jackson at its legendary Amateur Night." },
  { cat: "Sports",      text: "Jesse Owens won four gold medals at the 1936 Berlin Olympics, directly dismantling Hitler's claims of Aryan racial superiority on the world stage." },
  { cat: "Sports",      text: "Simone Biles is the most decorated gymnast in World Championship history, with 30 world championship medals, and is widely considered the greatest gymnast of all time." },
  { cat: "Literature",  text: "Toni Morrison became the first African American to win the Nobel Prize in Literature in 1993, honored for novels like 'Beloved,' 'Song of Solomon,' and 'The Bluest Eye.'" },
  { cat: "Literature",  text: "Langston Hughes was a central figure of the Harlem Renaissance whose poetry captured the joys, sorrows, and dreams of African American life with unmatched directness." },
  { cat: "History",     text: "The Haitian Revolution (1791–1804) was the only successful slave revolution in world history, founding Haiti as the first Black republic." },
  { cat: "History",     text: "Harriet Tubman made 13 missions to rescue approximately 70 enslaved people and later said, 'I never ran my train off the track and I never lost a passenger.'" },
  { cat: "Business",    text: "Madam C.J. Walker became the first self-made female millionaire in America — of any race — building a hair care empire and employing thousands of Black women." },
  { cat: "Business",    text: "Berry Gordy turned an $800 loan into Motown Records, making it the largest Black-owned business in the United States for many years." },
  { cat: "Heritage",    text: "Juneteenth marks the 1865 day enslaved people in Galveston, Texas finally learned of their freedom — more than two years after the Emancipation Proclamation was issued." },
  { cat: "Heritage",    text: "The Great Migration (1910–1970) saw six million African Americans leave the rural South for Northern cities, reshaping American politics, music, labor, and culture." },
  { cat: "Science",     text: "Dr. Charles Drew pioneered blood banking techniques and plasma preservation — his work during World War II saved tens of thousands of lives." },
  { cat: "Science",     text: "Katherine Johnson, Dorothy Vaughan, and Mary Jackson — NASA mathematicians — were essential to early U.S. spaceflight, calculating trajectories for the first American astronauts." },
];

function getRandomFact() {
  return FACTS[Math.floor(Math.random() * FACTS.length)];
}
```

- [ ] **Step 2: Add facts UI markup**

Replace the `<!-- Facts demo — Task 6 -->` comment inside `<div class="demo-stage" id="facts-stage">` with:

```html
<article class="fact-article" id="fact-display">
  <figure class="fact-figure">
    <span class="fact-cat" id="fact-cat">—</span>
    <blockquote class="fact-quote" id="fact-quote">
      Click the button to reveal a fact.
    </blockquote>
  </figure>
  <details class="fact-details">
    <summary>About this project</summary>
    <p>Facts are stored in a structured JavaScript array, each with a category and text. The <code>getRandomFact()</code> function selects one at random. Semantic elements — <code>&lt;article&gt;</code>, <code>&lt;figure&gt;</code>, <code>&lt;blockquote&gt;</code>, <code>&lt;details&gt;</code> — are used throughout for accessible, meaningful markup.</p>
  </details>
</article>
<button class="fact-btn" id="fact-btn">Show random fact</button>

<script>
  (function() {
    const catEl   = document.getElementById('fact-cat');
    const quoteEl = document.getElementById('fact-quote');

    document.getElementById('fact-btn').addEventListener('click', function() {
      const fact = getRandomFact();
      catEl.textContent   = fact.cat;
      quoteEl.textContent = fact.text;
      quoteEl.style.animation = 'none';
      quoteEl.offsetHeight; // force reflow
      quoteEl.style.animation = '';
    });
  })();
</script>
```

- [ ] **Step 3: Add facts CSS**

Append to `portfolio/style.css`:

```css
/* ── Section 3: Black Culture Facts ── */
.fact-article {
  display: flex;
  flex-direction: column;
  gap: 1rem;
  flex: 1;
  margin-bottom: 1.25rem;
}

.fact-figure { margin: 0; }

.fact-cat {
  display: inline-block;
  font-size: 0.65rem;
  font-weight: 700;
  letter-spacing: 0.12em;
  text-transform: uppercase;
  color: var(--accent-html);
  background: #D6E8D4;
  padding: 0.2rem 0.6rem;
  border-radius: 20px;
  margin-bottom: 0.75rem;
}

.fact-quote {
  font-family: var(--font-serif);
  font-size: clamp(0.9rem, 1.8vw, 1.05rem);
  line-height: 1.75;
  color: var(--text);
  border-left: 3px solid var(--accent-html);
  padding-left: 1rem;
  animation: fact-fade 0.4s ease;
}

@keyframes fact-fade {
  from { opacity: 0; transform: translateY(6px); }
  to   { opacity: 1; transform: translateY(0); }
}

.fact-details {
  font-size: 0.8rem;
  color: var(--text-soft);
  border: 1px solid var(--border);
  border-radius: 6px;
  overflow: hidden;
}

.fact-details summary {
  padding: 0.5rem 0.75rem;
  font-weight: 500;
  cursor: pointer;
  user-select: none;
}

.fact-details p {
  padding: 0.5rem 0.75rem 0.75rem;
  border-top: 1px solid var(--border);
  line-height: 1.6;
}

.fact-details code {
  font-size: 0.75rem;
  background: var(--bg);
  padding: 0.1rem 0.3rem;
  border-radius: 3px;
  font-family: 'Courier New', monospace;
}

.fact-btn {
  align-self: flex-start;
  padding: 0.55rem 1.25rem;
  background: var(--accent-html);
  color: #fff;
  border-radius: 6px;
  font-size: 0.875rem;
  font-weight: 600;
  transition: opacity 0.15s;
}

.fact-btn:hover { opacity: 0.85; }
```

- [ ] **Step 4: Open browser and verify**

Open `portfolio/index.html`. Expected:
- Facts section shows a blockquote placeholder and "Show random fact" button
- Clicking the button shows a random fact with a category badge and a subtle fade-in animation
- The `<details>` element expands to show the technical explanation when clicked
- Each click shows a different fact

- [ ] **Step 5: Commit**

```bash
cd ~/Documents/Coding/portfolio
git add index.html style.css demos/facts.js
git commit -m "feat: add black culture facts demo — semantic HTML5, random fact, details/summary"
```

---

### Task 7: Final Polish

**Files:**
- Modify: `portfolio/index.html` (code element styles)
- Modify: `portfolio/style.css`

- [ ] **Step 1: Add code element styles and footer**

Append to `portfolio/style.css`:

```css
/* ── Inline code ── */
code {
  font-size: 0.8em;
  background: var(--border);
  padding: 0.1em 0.35em;
  border-radius: 3px;
  font-family: 'Courier New', Courier, monospace;
}

/* ── Footer ── */
footer {
  text-align: center;
  padding: 3rem 2rem;
  font-size: 0.8rem;
  color: var(--text-soft);
  border-top: 1px solid var(--border);
}
```

Add a `<footer>` before the closing `</body>` tag in `index.html`, after `</main>`:

```html
<footer>
  Built with HTML5, CSS3 &amp; JavaScript &mdash; no frameworks.
</footer>
```

- [ ] **Step 2: Final browser walkthrough**

Open `portfolio/index.html`. Check all of the following:

1. Nav links scroll to each section smoothly
2. CSS section: words cycle continuously, cards lift on hover
3. JS section: Generate produces correct note names (verify C Major = C E G)
4. HTML5 section: random fact button works, category badge updates, details/summary opens
5. Resize browser to under 768px — all three sections become single-column
6. No console errors

- [ ] **Step 3: Final commit**

```bash
cd ~/Documents/Coding/portfolio
git add index.html style.css
git commit -m "feat: add footer, code styles — portfolio complete"
```

---

## Adding Future Projects

To add a 4th demo later:

1. Add a new `<section class="demo-section" id="your-id">` block following the same pattern in `index.html`
2. Add a nav link `<li><a href="#your-id">Label</a></li>`
3. Add any new JS to a file in `demos/` and link it before `</body>`
4. Any section-specific CSS goes in `style.css` under a `/* ── Section N ── */` comment

No other files need to change.
