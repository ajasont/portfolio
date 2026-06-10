'use strict';

/* ════════════════════════════════════════════════════════════
   Claude Requests Dashboard
   A "request" is a message you (the human) sent to Claude.
   Data sources:
     1. Generated sample data (default, clearly labeled)
     2. conversations.json from the claude.ai data export,
        parsed entirely client-side.
   ════════════════════════════════════════════════════════════ */

/* ── State ── */
const state = {
  conversations: [],   // [{ id, name, created, requests: [{ time, text }] }]
  range: 'all',        // timeline range: '30' | '90' | 'all'
  query: '',
  sort: 'newest',
  shown: 25,           // conversations currently rendered in the list
};

const PAGE_SIZE = 25;

/* ── Utilities ── */

function escapeHTML(str) {
  return str.replace(/[&<>"']/g, c => ({
    '&': '&amp;', '<': '&lt;', '>': '&gt;', '"': '&quot;', "'": '&#39;',
  }[c]));
}

function fmtDate(d) {
  return d.toLocaleDateString(undefined, { month: 'short', day: 'numeric', year: 'numeric' });
}

function fmtDateShort(d) {
  return d.toLocaleDateString(undefined, { month: 'short', day: 'numeric' });
}

function fmtDateTime(d) {
  return d.toLocaleDateString(undefined, { month: 'short', day: 'numeric' }) + ' ' +
         d.toLocaleTimeString(undefined, { hour: 'numeric', minute: '2-digit' });
}

function dayKey(d) {
  return d.getFullYear() + '-' + String(d.getMonth() + 1).padStart(2, '0') + '-' +
         String(d.getDate()).padStart(2, '0');
}

/* ── Sample Data ──
   Deterministic, seeded generator so the dashboard always looks
   the same and clearly isn't anyone's real history. */

function mulberry32(seed) {
  return function () {
    seed |= 0; seed = (seed + 0x6D2B79F5) | 0;
    let t = Math.imul(seed ^ (seed >>> 15), 1 | seed);
    t = (t + Math.imul(t ^ (t >>> 7), 61 | t)) ^ t;
    return ((t ^ (t >>> 14)) >>> 0) / 4294967296;
  };
}

function generateSampleData() {
  const rand = mulberry32(20260610);
  const titles = [
    'Debugging a flexbox layout', 'Draft email to landlord', 'Explain CSS grid vs flexbox',
    'Refactor chord generator JS', 'Trip planning: Lisbon in October', 'SQL query optimization',
    'Resume bullet point review', 'Regex for parsing log files', 'Meal prep ideas for the week',
    'Portfolio site accessibility audit', 'Explain event delegation', 'Cover letter feedback',
    'Git rebase vs merge', 'Brainstorm side project names', 'API error handling patterns',
    'Translate paragraph to Spanish', 'Workout plan: 3 days a week', 'Summarize research paper',
    'Dark mode CSS strategy', 'Interview prep: system design', 'Fix npm dependency conflict',
    'Write unit tests for parser', 'Book recommendations: sci-fi', 'Explain closures simply',
    'Budget spreadsheet formulas', 'Service worker caching', 'Naming a function well',
    'Markdown table generator', 'Improve landing page copy', 'Learn TypeScript roadmap',
  ];
  const prompts = [
    'Can you help me figure out why this isn\'t working the way I expect?',
    'Here\'s what I have so far — what would you improve?',
    'Can you explain that in simpler terms?',
    'That worked, but now I\'m seeing a different issue.',
    'How would you approach this from scratch?',
    'Can you rewrite this to be cleaner and easier to read?',
    'What are the trade-offs between these two approaches?',
    'Give me three options and tell me which you\'d pick.',
    'Can you walk me through this step by step?',
    'Almost perfect — one more tweak to the last part?',
    'What edge cases am I missing here?',
    'Can you make this shorter without losing the meaning?',
  ];

  const now = new Date(2026, 5, 10, 12, 0, 0); // fixed "today" for determinism
  const conversations = [];

  for (let i = 0; i < 52; i++) {
    const daysAgo = Math.floor(rand() * 180);
    const start = new Date(now);
    start.setDate(start.getDate() - daysAgo);
    // skew toward afternoon/evening hours
    start.setHours(9 + Math.floor(rand() * 13), Math.floor(rand() * 60), 0, 0);

    const requestCount = 1 + Math.floor(rand() * rand() * 14);
    const requests = [];
    let t = start.getTime();
    for (let m = 0; m < requestCount; m++) {
      requests.push({
        time: new Date(t),
        text: prompts[Math.floor(rand() * prompts.length)],
      });
      t += (2 + Math.floor(rand() * 18)) * 60 * 1000; // 2–20 min between requests
    }

    conversations.push({
      id: 'sample-' + i,
      name: titles[i % titles.length],
      created: start,
      requests,
    });
  }

  return conversations;
}

/* ── claude.ai Export Parser ──
   conversations.json is an array of conversations, each with
   chat_messages whose sender is "human" or "assistant". We are
   defensive about shape since the export format has varied. */

function messageText(msg) {
  if (typeof msg.text === 'string' && msg.text) return msg.text;
  if (Array.isArray(msg.content)) {
    return msg.content
      .map(part => (typeof part === 'string' ? part : part && part.text) || '')
      .join(' ')
      .trim();
  }
  return '';
}

function normalizeExport(raw) {
  const list = Array.isArray(raw) ? raw : raw && raw.conversations;
  if (!Array.isArray(list)) {
    throw new Error('Unrecognized format — expected the conversations.json from a claude.ai data export.');
  }

  const conversations = [];
  for (const c of list) {
    if (!c || typeof c !== 'object') continue;
    const messages = Array.isArray(c.chat_messages) ? c.chat_messages : [];
    const requests = [];
    for (const m of messages) {
      if (!m || m.sender !== 'human') continue;
      const time = new Date(m.created_at || c.created_at || 0);
      if (isNaN(time)) continue;
      requests.push({ time, text: messageText(m) });
    }
    requests.sort((a, b) => a.time - b.time);

    const created = new Date(c.created_at || (requests[0] && requests[0].time) || 0);
    conversations.push({
      id: c.uuid || 'conv-' + conversations.length,
      name: (c.name || '').trim() || 'Untitled conversation',
      created: isNaN(created) ? (requests[0] ? requests[0].time : new Date(0)) : created,
      requests,
    });
  }

  if (!conversations.length) {
    throw new Error('No conversations found in that file.');
  }
  return conversations;
}

/* ── Derived Data ── */

function allRequests() {
  const out = [];
  for (const c of state.conversations) for (const r of c.requests) out.push(r);
  out.sort((a, b) => a.time - b.time);
  return out;
}

/* ── Rendering: Stats ── */

function renderStats() {
  const requests = allRequests();
  const byDay = new Map();
  for (const r of requests) {
    byDay.set(dayKey(r.time), (byDay.get(dayKey(r.time)) || 0) + 1);
  }

  let busiestKey = null, busiestCount = 0;
  for (const [k, n] of byDay) {
    if (n > busiestCount) { busiestKey = k; busiestCount = n; }
  }

  const set = (id, val) => { document.getElementById(id).textContent = val; };
  set('stat-requests', requests.length.toLocaleString());
  set('stat-conversations', state.conversations.length.toLocaleString());
  set('stat-active-days', byDay.size.toLocaleString());
  set('stat-avg', byDay.size ? (requests.length / byDay.size).toFixed(1) : '—');
  set('stat-busiest', busiestKey
    ? `${fmtDateShort(new Date(busiestKey + 'T12:00'))} · ${busiestCount}`
    : '—');
  set('stat-range', requests.length ? fmtDate(requests[0].time) : '—');
}

/* ── Rendering: Charts ── */

function renderBars(el, values, labelFn) {
  const max = Math.max(1, ...values.map(v => v.count));
  el.innerHTML = values.map(v => {
    const pct = Math.round((v.count / max) * 100);
    return `<div class="bar${v.count === 0 ? ' is-zero' : ''}" style="height:${Math.max(pct, 2)}%" title="${escapeHTML(labelFn(v))}"></div>`;
  }).join('');
}

function renderTimeline() {
  const requests = allRequests();
  const el = document.getElementById('timeline-chart');
  const labelsEl = document.getElementById('timeline-labels');
  if (!requests.length) { el.innerHTML = ''; labelsEl.innerHTML = ''; return; }

  const last = requests[requests.length - 1].time;
  const end = new Date(last.getFullYear(), last.getMonth(), last.getDate());

  let start, bucketDays;
  if (state.range === 'all') {
    const first = requests[0].time;
    start = new Date(first.getFullYear(), first.getMonth(), first.getDate());
    const span = Math.max(1, Math.round((end - start) / 86400000) + 1);
    bucketDays = span > 120 ? 7 : 1; // weekly buckets once the span gets long
  } else {
    bucketDays = 1;
    start = new Date(end);
    start.setDate(start.getDate() - (Number(state.range) - 1));
  }

  const buckets = [];
  for (let d = new Date(start); d <= end; d.setDate(d.getDate() + bucketDays)) {
    buckets.push({ date: new Date(d), count: 0 });
  }
  for (const r of requests) {
    if (r.time < start) continue;
    const idx = Math.floor((r.time - start) / (86400000 * bucketDays));
    if (buckets[idx]) buckets[idx].count++;
  }

  renderBars(el, buckets, b => bucketDays === 1
    ? `${fmtDate(b.date)} — ${b.count} request${b.count === 1 ? '' : 's'}`
    : `Week of ${fmtDate(b.date)} — ${b.count} request${b.count === 1 ? '' : 's'}`);

  labelsEl.innerHTML =
    `<span>${escapeHTML(fmtDateShort(buckets[0].date))}</span>` +
    `<span>${escapeHTML(fmtDateShort(buckets[buckets.length - 1].date))}</span>`;
}

function renderDow() {
  const names = ['Sun', 'Mon', 'Tue', 'Wed', 'Thu', 'Fri', 'Sat'];
  const counts = names.map(n => ({ name: n, count: 0 }));
  for (const r of allRequests()) counts[r.time.getDay()].count++;

  renderBars(document.getElementById('dow-chart'), counts,
    v => `${v.name} — ${v.count} request${v.count === 1 ? '' : 's'}`);
  document.getElementById('dow-labels').innerHTML =
    names.map(n => `<span>${n}</span>`).join('');
}

function renderHours() {
  const counts = Array.from({ length: 24 }, (_, h) => ({ hour: h, count: 0 }));
  for (const r of allRequests()) counts[r.time.getHours()].count++;

  renderBars(document.getElementById('hours-chart'), counts, v => {
    const h12 = v.hour % 12 || 12;
    const ampm = v.hour < 12 ? 'am' : 'pm';
    return `${h12}${ampm} — ${v.count} request${v.count === 1 ? '' : 's'}`;
  });
  document.getElementById('hours-labels').innerHTML =
    ['12am', '6am', '12pm', '6pm', '11pm'].map(t => `<span>${t}</span>`).join('');
}

/* ── Rendering: Conversation Browser ── */

function filteredConversations() {
  const q = state.query.trim().toLowerCase();
  let list = state.conversations;

  if (q) {
    list = list.filter(c =>
      c.name.toLowerCase().includes(q) ||
      c.requests.some(r => r.text.toLowerCase().includes(q)));
  }

  list = list.slice();
  if (state.sort === 'newest') list.sort((a, b) => b.created - a.created);
  else if (state.sort === 'oldest') list.sort((a, b) => a.created - b.created);
  else list.sort((a, b) => b.requests.length - a.requests.length);

  return list;
}

function renderList() {
  const list = filteredConversations();
  const visible = list.slice(0, state.shown);
  const container = document.getElementById('conversation-list');
  const countEl = document.getElementById('browser-count');
  const moreBtn = document.getElementById('show-more');

  countEl.textContent = state.query
    ? `${list.length} of ${state.conversations.length} conversations match`
    : `${list.length} conversations`;

  if (!list.length) {
    container.innerHTML = '<p class="empty-note">No conversations match your search.</p>';
    moreBtn.hidden = true;
    return;
  }

  container.innerHTML = visible.map(c => `
    <details class="convo">
      <summary>
        <span class="convo-name">${escapeHTML(c.name)}</span>
        <span class="convo-badge">${c.requests.length} request${c.requests.length === 1 ? '' : 's'}</span>
        <span class="convo-date">${escapeHTML(fmtDate(c.created))}</span>
      </summary>
      <ul class="convo-messages">
        ${c.requests.map(r => `
          <li>
            <span class="msg-time">${escapeHTML(fmtDateTime(r.time))}</span>
            <span class="msg-text">${escapeHTML(r.text) || '<em>(no text)</em>'}</span>
          </li>`).join('')}
      </ul>
    </details>`).join('');

  moreBtn.hidden = visible.length >= list.length;
}

function renderAll() {
  renderStats();
  renderTimeline();
  renderDow();
  renderHours();
  renderList();
}

/* ── Import Handling ── */

function showImportError(msg) {
  const el = document.getElementById('import-error');
  el.textContent = msg;
  el.hidden = !msg;
}

function loadFile(file) {
  showImportError('');
  if (!file) return;
  if (!/\.json$/i.test(file.name)) {
    showImportError('Please choose a .json file — the conversations.json from your export.');
    return;
  }

  const reader = new FileReader();
  reader.onload = () => {
    try {
      const conversations = normalizeExport(JSON.parse(reader.result));
      state.conversations = conversations;
      state.shown = PAGE_SIZE;

      const badge = document.getElementById('source-badge');
      badge.textContent = `Your data · ${conversations.length.toLocaleString()} conversations`;
      badge.classList.add('is-live');
      document.querySelector('.import-zone p strong').textContent = 'Viewing your data.';

      renderAll();
    } catch (err) {
      showImportError(err instanceof SyntaxError
        ? 'That file isn\'t valid JSON. Make sure you unzipped the export first.'
        : err.message);
    }
  };
  reader.onerror = () => showImportError('Could not read that file. Please try again.');
  reader.readAsText(file);
}

/* ── Event Wiring ── */

document.getElementById('import-btn').addEventListener('click', () => {
  document.getElementById('file-input').click();
});

document.getElementById('file-input').addEventListener('change', e => {
  loadFile(e.target.files[0]);
  e.target.value = ''; // allow re-importing the same file
});

const zone = document.getElementById('import-zone');
['dragenter', 'dragover'].forEach(evt => zone.addEventListener(evt, e => {
  e.preventDefault();
  zone.classList.add('is-dragover');
}));
['dragleave', 'drop'].forEach(evt => zone.addEventListener(evt, e => {
  e.preventDefault();
  zone.classList.remove('is-dragover');
}));
zone.addEventListener('drop', e => {
  loadFile(e.dataTransfer.files[0]);
});

document.querySelectorAll('.range-toggle button').forEach(btn => {
  btn.addEventListener('click', () => {
    state.range = btn.dataset.range;
    document.querySelectorAll('.range-toggle button').forEach(b =>
      b.setAttribute('aria-pressed', String(b === btn)));
    renderTimeline();
  });
});

document.getElementById('search-input').addEventListener('input', e => {
  state.query = e.target.value;
  state.shown = PAGE_SIZE;
  renderList();
});

document.getElementById('sort-select').addEventListener('change', e => {
  state.sort = e.target.value;
  state.shown = PAGE_SIZE;
  renderList();
});

document.getElementById('show-more').addEventListener('click', () => {
  state.shown += PAGE_SIZE;
  renderList();
});

/* ── Init ── */
state.conversations = generateSampleData();
renderAll();
