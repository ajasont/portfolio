# Portfolio Design Spec
**Date:** 2026-04-24
**Project:** Single-page HTML/CSS/JS portfolio

---

## Goal

A single-page portfolio that demonstrates HTML5, CSS3, and JavaScript proficiency to creative collaborators and companies evaluating technical fluency. The audience is not recruiters for developer roles — it's designers, nonprofit orgs, and creative partners who want to know "can this person build what they're imagining?"

The page itself must be visually impressive. It doesn't just describe the work — it *is* the work.

---

## Structure

A single `index.html` with a sticky top nav linking to three named scroll sections. Each section has a two-column layout: left column is a brief written description of the demo (what was built, what technique it highlights), right column contains the live interactive demo embedded inline. On mobile, columns stack vertically.

The page-level layout (CSS Grid, Flexbox, custom properties, smooth scroll) is itself a passive demonstration of CSS mastery before the user interacts with anything.

---

## The Three Demo Sections

### Section 1 — CSS Showcase (clean/minimal)
**Demonstrates:** CSS animations, `@keyframes`, custom properties, Grid layout, hover states

An animated typography piece: a bold headline that cycles through words using pure CSS — no JavaScript. Below it, a set of styled cards with hover transitions, using CSS custom properties for consistent theming. This section shows CSS depth beyond copy-paste.

### Section 2 — JavaScript Interactive Tool (functional/purposeful)
**Demonstrates:** DOM manipulation, event handling, dynamic rendering

A polished web UI wrapping the existing `logic-chord-generator` logic (`chord-generator.js`). User selects a root note and chord type; JavaScript renders the resulting notes as a row of styled note blocks (each block shows the note name). The core logic already exists — this section is about building a clean, usable interface around it.

### Section 3 — HTML5 Content & Semantics (bold/expressive)
**Demonstrates:** Semantic HTML5 elements (`<article>`, `<figure>`, `<blockquote>`, `<details>`), accessible markup, content structure

A visually rich redesign of the existing `black-culture-facts` project. Strong typography, a defined color palette, and a "Show random fact" button (minimal JS) that ties the section back to interactivity. Shows content structure and semantic thinking, not just visual styling.

---

## File Structure

```
portfolio/
├── index.html          ← page shell, nav, three section blocks
├── style.css           ← all layout, theming, animations
├── demos/
│   ├── chord.js        ← existing chord generator logic (ported from logic-chord-generator)
│   └── facts.js        ← random fact button logic
└── docs/
    └── superpowers/
        └── specs/
            └── 2026-04-24-portfolio-design.md
```

---

## Extensibility

Each demo section follows a consistent HTML wrapper pattern. Adding a future project means:
1. Copy the section block HTML
2. Drop in new demo content/script
3. Add a nav link

No frameworks, no build tools, no CDN dependencies. The entire portfolio runs by opening `index.html` in a browser. This is intentional — it's a quiet signal of clean, dependency-free craft to any technical reviewer who inspects the source.

---

## Design Constraints

- **Zero external dependencies** — no jQuery, React, Bootstrap, or CDN links
- **Mobile responsive** — single column on small screens
- **Self-contained** — one folder, shareable as a zip or hosted on GitHub Pages
- **Extensible by default** — new sections require no structural changes to existing code

---

## Success Criteria

A collaborator or creative partner who visits the page should come away thinking:
- "This person understands how the web works"
- "The work looks intentional, not templated"
- "I could imagine working with them on something technical"

The page does not need to look like a developer portfolio. It should look like a *designer who can code*.
