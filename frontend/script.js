/* KernelCraft interactive browser simulator. Runs locally; no server or API required. */
'use strict';

const $ = (id) => document.getElementById(id);

const PAGE_NAMES = {dashboard: 'Dashboard', process: 'Process Management', cpu: 'CPU Scheduling', memory: 'Memory Management', paging: 'Page Replacement', deadlock: 'Deadlock Detection', filesystem: 'File System', disk: 'Disk Scheduling', stack: 'Stack', persistence: 'Data Persistence'};
// Optional callbacks run when a page opens, keyed by page id (persistence.js registers one).
const PAGE_ENTER = {};
const ALGORITHM_NAMES = {FCFS: 'FCFS', SJF: 'SJF', Priority: 'Priority', RR: 'Round Robin'};
const STEP_MS = 520;
const STACK_CAPACITY = 100;
const SAMPLE_PROCESSES = [
  {pid: 1, name: 'init', arrival: 0, burst: 5, priority: 2},
  {pid: 2, name: 'shell', arrival: 1, burst: 3, priority: 1},
  {pid: 3, name: 'logger', arrival: 2, burst: 8, priority: 4},
  {pid: 4, name: 'cron', arrival: 3, burst: 6, priority: 3},
  {pid: 5, name: 'netd', arrival: 4, burst: 2, priority: 2},
];

let processes = [];
let fileSystem = [{id: 0, name: 'Root', type: 'directory', parent: null}];
let nextNodeId = 1;
let selectedDirectory = 0;
let stack = [];
let cpuResult = null, memoryResult = null, pagingResult = null, graphResult = null, diskResult = null;


/* ---------- Helpers ---------- */

function icon(name, className = '') {
  return `<svg class="${`icon ${className}`.trim()}" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.5" stroke-linecap="round" stroke-linejoin="round" aria-hidden="true" focusable="false">${ICONS[name] || ''}</svg>`;
}
function hydrateIcons(root = document) {
  root.querySelectorAll('i[data-icon]').forEach(el => { el.outerHTML = icon(el.dataset.icon, el.className); });
}
function escapeHtml(s) { return String(s).replace(/[&<>"']/g, c => ({'&':'&amp;','<':'&lt;','>':'&gt;','"':'&quot;',"'":'&#39;'}[c])); }
function pad(n) { return String(n).padStart(2, '0'); }
function fmt(n) { return Number.isInteger(n) ? String(n) : n.toFixed(2); }
function readNumber(id) { const raw = $(id).value.trim(); return raw === '' ? NaN : Number(raw); }
function parseList(text) {
  const cleaned = text.trim().replace(/^[\s,]+|[\s,]+$/g, '');
  if (!cleaned) return [];
  const values = cleaned.split(/[\s,]+/).map(Number);
  if (values.some(n => !Number.isFinite(n))) throw new Error('Please enter numeric values only.');
  return values;
}
// Pages use #/name so the hash never matches a section id and triggers an anchor jump.
function hashPage() { return location.hash.replace(/^#\/?/, ''); }
function showResults(key, visible) {
  document.querySelectorAll(`[data-results="${key}"]`).forEach(el => { el.hidden = !visible; });
  document.querySelectorAll(`[data-empty="${key}"]`).forEach(el => { el.hidden = visible; });
}
function revealInScroller(scroller, el) {
  const start = el.offsetLeft, end = start + el.offsetWidth;
  if (start < scroller.scrollLeft || end > scroller.scrollLeft + scroller.clientWidth) scroller.scrollLeft = start - scroller.clientWidth / 2;
}


/* ---------- Notifications ---------- */

let toastTimer = null;
function notify(message, {fields = [], tone = 'error', title} = {}) {
  clearFieldErrors();
  fields.forEach(id => $(id).classList.add('has-error'));
  const isError = tone === 'error', toast = $('toast');
  toast.className = `toast${isError ? ' is-error' : ''}`;
  toast.setAttribute('role', isError ? 'alert' : 'status');
  toast.innerHTML = `${icon(isError ? 'circle-alert' : 'check')}<div><span class="label">${title || (isError ? 'Check input' : 'Done')}</span><p>${escapeHtml(message)}</p></div><button class="toast-close" type="button" aria-label="Dismiss">${icon('x')}</button>`;
  toast.hidden = false;
  void toast.offsetWidth;
  toast.classList.add('is-visible');
  clearTimeout(toastTimer);
  toastTimer = setTimeout(hideToast, isError ? 5000 : 2600);
  if (fields.length) $(fields[0]).focus();
}
function hideToast() {
  const toast = $('toast');
  toast.classList.remove('is-visible');
  clearTimeout(toastTimer);
  toastTimer = setTimeout(() => { toast.hidden = true; }, 180);
}
function clearFieldErrors() { document.querySelectorAll('.has-error').forEach(el => el.classList.remove('has-error')); }

function setStatus(text, step = -1) {
  $('statusText').textContent = text;
  $('statusPill').classList.toggle('is-playing', step >= 0);
  document.querySelectorAll('#statusWave i').forEach((bar, i) => bar.classList.toggle('is-current', step >= 0 && i === step % 4));
}


/* ---------- Theme ---------- */

const THEME_KEY = 'kernelcraft-theme';
let themeFadeTimer = null;
function renderThemeToggle() {
  const light = document.documentElement.dataset.theme === 'light', toggle = $('themeToggle');
  toggle.setAttribute('aria-checked', String(light));
  toggle.title = light ? 'Switch to dark theme' : 'Switch to light theme';
  $('themeKnob').innerHTML = icon(light ? 'sun' : 'moon');
}
function toggleTheme() {
  const root = document.documentElement, light = root.dataset.theme !== 'light';
  root.classList.add('theme-fading');
  if (light) root.dataset.theme = 'light'; else delete root.dataset.theme;
  try { localStorage.setItem(THEME_KEY, light ? 'light' : 'dark'); } catch (e) { /* storage blocked: theme lasts for this visit */ }
  renderThemeToggle();
  clearTimeout(themeFadeTimer);
  themeFadeTimer = setTimeout(() => root.classList.remove('theme-fading'), 200);
}


/* ---------- Navigation & tabs ---------- */

function openPage(name) {
  if (!PAGE_NAMES[name]) name = 'dashboard';
  Player.stopAll();
  document.querySelectorAll('.page').forEach(p => p.classList.toggle('is-active', p.id === name));
  document.querySelectorAll('.nav-item').forEach(n => {
    const active = n.dataset.page === name;
    n.classList.toggle('is-active', active);
    if (active) n.setAttribute('aria-current', 'page'); else n.removeAttribute('aria-current');
  });
  $('currentPage').textContent = PAGE_NAMES[name];
  document.title = name === 'dashboard' ? 'KernelCraft | OS Simulator' : `${PAGE_NAMES[name]} | KernelCraft`;
  if (hashPage() !== name) { try { history.replaceState(null, '', `#/${name}`); } catch (e) { /* file:// in some browsers */ } }
  window.scrollTo(0, 0);
  revealInScroller(document.querySelector('.nav'), document.querySelector('.nav-item.is-active'));
  // SVG charts are sized to their container, which has no width while the page is hidden.
  if (name === 'disk' && diskResult) renderDiskChart();
  if (name === 'deadlock' && graphResult) renderGraph();
  if (PAGE_ENTER[name]) PAGE_ENTER[name]();
}

const tabHandlers = {};
function initTabs(id, onChange) {
  const group = $(id), tabs = [...group.querySelectorAll('.tab')];
  tabHandlers[id] = onChange;
  group.addEventListener('click', e => { const tab = e.target.closest('.tab'); if (tab) selectTab(id, tab.dataset.value); });
  group.addEventListener('keydown', e => {
    const i = tabs.indexOf(document.activeElement);
    const next = {ArrowRight: i + 1, ArrowLeft: i - 1, Home: 0, End: tabs.length - 1}[e.key];
    if (i < 0 || next === undefined) return;
    e.preventDefault();
    const tab = tabs[(next + tabs.length) % tabs.length];
    tab.focus();
    selectTab(id, tab.dataset.value);
  });
}
function selectTab(id, value, silent = false) {
  if (tabValue(id) === value) return;
  $(id).querySelectorAll('.tab').forEach(t => {
    const on = t.dataset.value === value;
    t.setAttribute('aria-selected', String(on));
    t.tabIndex = on ? 0 : -1;
  });
  if (!silent) tabHandlers[id](value);
}
function tabValue(id) { return $(id).querySelector('[aria-selected="true"]').dataset.value; }


/* ---------- Step-through player ---------- */

class Player {
  static all = [];
  static stopAll() { Player.all.forEach(p => p.pause()); }

  constructor(root, name) {
    this.name = name;
    this.count = 0;
    this.index = 0;
    this.timer = null;
    root.innerHTML = `
      <button class="btn btn-primary btn-play" type="button" aria-label="Play"></button>
      <div class="waveform" role="slider" tabindex="0" aria-label="${name} playback position" aria-valuemin="1"></div>
      <div class="player-meta"><span class="label"></span><span class="player-now"></span></div>`;
    this.button = root.querySelector('.btn-play');
    this.wave = root.querySelector('.waveform');
    this.countEl = root.querySelector('.player-meta .label');
    this.nowEl = root.querySelector('.player-now');
    this.button.addEventListener('click', () => (this.timer ? this.pause() : this.play()));
    this.wave.addEventListener('click', e => { const bar = e.target.closest('.bar'); if (bar) this.jump(Number(bar.dataset.i)); });
    this.wave.addEventListener('keydown', e => {
      const target = {ArrowRight: this.index + 1, ArrowUp: this.index + 1, ArrowLeft: this.index - 1, ArrowDown: this.index - 1, Home: 0, End: this.count - 1}[e.key];
      if (target === undefined || !this.count) return;
      e.preventDefault();
      this.jump(target);
    });
    Player.all.push(this);
  }

  load(heights, onStep, describe) {
    this.pause();
    this.count = heights.length;
    this.onStep = onStep;
    this.describe = describe;
    this.wave.setAttribute('aria-valuemax', this.count);
    this.wave.innerHTML = heights.map((h, i) => `<span class="bar" data-i="${i}" style="height:${Math.max(10, Math.round(h * 100))}%"></span>`).join('');
    this.bars = [...this.wave.children];
    this.button.classList.add('is-queued');
    this.seek(this.count - 1);
  }

  seek(i) {
    this.index = Math.max(0, Math.min(this.count - 1, i));
    this.bars.forEach((bar, j) => bar.classList.toggle('is-current', j === this.index));
    const {count, now} = this.describe(this.index);
    this.countEl.textContent = count;
    this.nowEl.textContent = now;
    this.wave.setAttribute('aria-valuenow', this.index + 1);
    this.wave.setAttribute('aria-valuetext', `${count}. ${now}`);
    revealInScroller(this.wave, this.bars[this.index]);
    this.onStep(this.index);
    this.updateButton();
    if (this.timer) setStatus(`Playing · ${this.name}`, this.index);
  }

  jump(i) { this.pause(); this.seek(i); }

  play() {
    Player.stopAll();
    if (this.index >= this.count - 1) this.seek(0);
    this.timer = setInterval(() => (this.index >= this.count - 1 ? this.pause() : this.seek(this.index + 1)), STEP_MS);
    this.updateButton();
    setStatus(`Playing · ${this.name}`, this.index);
  }

  pause() {
    if (!this.timer) return;
    clearInterval(this.timer);
    this.timer = null;
    this.updateButton();
    setStatus('Simulation ready');
  }

  reset() {
    this.pause();
    this.count = 0;
    this.wave.innerHTML = '';
    this.button.classList.remove('is-queued');
  }

  updateButton() {
    const playing = Boolean(this.timer), atEnd = this.index >= this.count - 1;
    const name = playing ? 'pause' : atEnd ? 'rotate-ccw' : 'play';
    if (this.button.dataset.icon !== name) { this.button.innerHTML = icon(name); this.button.dataset.icon = name; }
    this.button.setAttribute('aria-label', playing ? 'Pause' : atEnd ? 'Replay from start' : 'Play');
  }
}


/* ---------- Process management ---------- */

function addProcess() {
  const pid = readNumber('pid'), name = $('pname').value.trim();
  const arrival = readNumber('arrival'), burst = readNumber('burst'), priority = readNumber('priority');
  const invalid = [
    !(Number.isInteger(pid) && pid >= 0) && 'pid',
    !name && 'pname',
    !(Number.isFinite(arrival) && arrival >= 0) && 'arrival',
    !(Number.isFinite(burst) && burst > 0) && 'burst',
    !(Number.isFinite(priority) && priority >= 0) && 'priority',
  ].filter(Boolean);
  if (invalid.length) return notify('Enter a unique non-negative PID, a process name, arrival ≥ 0, burst > 0 and priority ≥ 0.', {fields: invalid});
  if (processes.some(p => p.pid === pid)) return notify('That PID already exists. Please use a unique PID.', {fields: ['pid']});
  processes.push({pid, name, arrival, burst, priority, status: 'Ready'});
  ['pid', 'pname', 'arrival', 'burst', 'priority'].forEach(id => { $(id).value = ''; });
  $('pid').focus();
  processesChanged();
}
function loadSampleProcesses() {
  const missing = SAMPLE_PROCESSES.filter(s => !processes.some(p => p.pid === s.pid));
  if (!missing.length) return notify('The sample processes are already loaded.', {tone: 'info'});
  processes.push(...missing.map(p => ({...p, status: 'Ready'})));
  processesChanged();
  notify(`Loaded ${missing.length} sample ${missing.length === 1 ? 'process' : 'processes'}.`, {tone: 'info', title: 'Sample set'});
}
function deleteProcess(pid) { processes = processes.filter(p => p.pid !== pid); processesChanged(); }
function processesChanged() { renderProcesses(); resetCPU(); }
function renderProcesses() {
  const n = processes.length, label = `${n} ${n === 1 ? 'process' : 'processes'}`;
  $('processTable').innerHTML = n
    ? processes.map(p => `<tr><td class="num">P${p.pid}</td><td>${escapeHtml(p.name)}</td><td class="num">${p.arrival}</td><td class="num">${p.burst}</td><td class="num">${p.priority}</td><td><span class="tag">${p.status}</span></td><td class="end"><button class="btn btn-ghost" type="button" data-action="delete-process" data-pid="${p.pid}" aria-label="Remove P${p.pid}">${icon('trash-2')}Remove</button></td></tr>`).join('')
    : `<tr class="is-empty"><td colspan="7"><div class="empty">${icon('activity')}<p>No processes yet. Add one above or load the sample set.</p></div></td></tr>`;
  $('processCount').textContent = label;
  $('cpuProcessCount').textContent = `${label} loaded`;
  $('cpuEmptyText').textContent = n ? 'Pick an algorithm and run the simulation to draw the Gantt chart.' : 'No processes yet. Add some in Process Management or load the sample set.';
  $('cpuEmptyActions').hidden = n > 0;
}


/* ---------- CPU scheduling ---------- */

function schedule(input, algorithm, quantum=2) {
  if (!input.length) throw new Error('Add at least one process first.');
  if (algorithm === 'RR' && (!Number.isInteger(quantum) || quantum <= 0)) throw new Error('Time quantum must be a positive integer.');
  const ps = input.map(p => ({...p, remaining:p.burst, completion:0}));
  const segments=[]; let time=0, done=0, guard=0;
  const addSegment=(p,start,end)=>{ if(end>start) segments.push({pid:p ? `P${p.pid}`:'IDLE',start,end}); };
  if (algorithm === 'FCFS' || algorithm === 'SJF' || algorithm === 'Priority') {
    const pending = [...ps];
    while(pending.length) {
      const ready = pending.filter(p => p.arrival <= time);
      if (!ready.length) { const next=Math.min(...pending.map(p=>p.arrival)); addSegment(null,time,next); time=next; continue; }
      ready.sort((a,b) => algorithm==='FCFS' ? a.arrival-b.arrival || input.indexOf(a)-input.indexOf(b) : algorithm==='SJF' ? a.burst-b.burst || a.arrival-b.arrival || a.pid-b.pid : a.priority-b.priority || a.arrival-b.arrival || a.pid-b.pid);
      const p=ready[0], start=time; time+=p.burst; p.completion=time; addSegment(p,start,time); pending.splice(pending.indexOf(p),1);
    }
  } else {
    const queue=[], pending=[...ps].sort((a,b)=>a.arrival-b.arrival || a.pid-b.pid); let index=0;
    while(done<ps.length) {
      while(index<pending.length && pending[index].arrival<=time) queue.push(pending[index++]);
      if(!queue.length) { const next=pending[index].arrival; addSegment(null,time,next); time=next; continue; }
      const p=queue.shift(), run=Math.min(quantum,p.remaining), start=time; time+=run; p.remaining-=run; addSegment(p,start,time);
      while(index<pending.length && pending[index].arrival<=time) queue.push(pending[index++]);
      if(p.remaining>0) queue.push(p); else {p.completion=time;done++;}
      if(++guard>100000) throw new Error('Simulation exceeded the safety limit.');
    }
  }
  const metrics=ps.map(p=>({pid:p.pid,name:p.name,arrival:p.arrival,burst:p.burst,ct:p.completion,tat:p.completion-p.arrival,wt:p.completion-p.arrival-p.burst}));
  return {algorithm,quantum,segments,metrics,avgWT:metrics.reduce((s,p)=>s+p.wt,0)/metrics.length,avgTAT:metrics.reduce((s,p)=>s+p.tat,0)/metrics.length};
}
function quantumFields(error) { return error.message.includes('quantum') ? ['quantum'] : []; }
function runScheduler() {
  try { cpuResult = schedule(processes, tabValue('cpuTabs'), Number($('quantum').value)); }
  catch (e) { return notify(e.message, {fields: quantumFields(e)}); }
  renderCPU();
}
function renderCPU() {
  const {algorithm, quantum, segments, metrics, avgWT, avgTAT} = cpuResult;
  const gantt = $('gantt'), table = $('cpuTable');
  $('avgWT').textContent = avgWT.toFixed(2);
  $('avgTAT').textContent = avgTAT.toFixed(2);
  $('makespan').textContent = segments[segments.length - 1].end;
  $('cpuProcesses').textContent = metrics.length;
  $('cpuAlgorithmLabel').textContent = algorithm === 'RR' ? `Round Robin · q = ${quantum}` : ALGORITHM_NAMES[algorithm];
  gantt.style.gridTemplateColumns = segments.map(s => `minmax(44px, ${s.end - s.start}fr)`).join(' ');
  gantt.innerHTML = segments.map((s, i) => `<div class="seg${s.pid === 'IDLE' ? ' is-idle' : ''}" data-i="${i}" title="${s.pid} · ${s.start}–${s.end}"><div class="seg-bar">${s.pid}</div><span class="seg-tick">${s.start}</span>${i === segments.length - 1 ? `<span class="seg-tick is-end">${s.end}</span>` : ''}</div>`).join('');
  table.innerHTML = metrics.map(m => `<tr data-pid="P${m.pid}"><td class="num">P${m.pid}</td><td>${escapeHtml(m.name)}</td><td class="num">${m.arrival}</td><td class="num">${m.burst}</td><td class="num">${m.ct}</td><td class="num">${m.tat}</td><td class="num">${m.wt}</td></tr>`).join('');
  showResults('cpu', true);
  const longest = Math.max(...segments.map(s => s.end - s.start));
  const segEls = [...gantt.children], rows = [...table.children];
  cpuPlayer.load(
    segments.map(s => (s.pid === 'IDLE' ? 0 : (s.end - s.start) / longest)),
    i => {
      segEls.forEach((el, j) => el.classList.toggle('is-current', j === i));
      rows.forEach(row => row.classList.toggle('is-active', row.dataset.pid === segments[i].pid));
      revealInScroller(gantt, segEls[i]);
    },
    i => {
      const s = segments[i];
      return {count: `Slice ${pad(i + 1)} / ${pad(segments.length)}`, now: `${s.pid === 'IDLE' ? 'CPU idle' : `Running ${s.pid}`} · t ${s.start} → ${s.end}`};
    },
  );
}
function resetCPU() {
  cpuResult = null;
  cpuPlayer.reset();
  showResults('cpu', false);
  $('compareCard').hidden = true;
}
function compareSchedulers() {
  const quantum = Number($('quantum').value);
  let results;
  try { results = ['FCFS', 'SJF', 'Priority', 'RR'].map(a => schedule(processes, a, quantum)); }
  catch (e) { return notify(e.message, {fields: quantumFields(e)}); }
  const maxWT = Math.max(...results.map(r => r.avgWT)) || 1, maxTAT = Math.max(...results.map(r => r.avgTAT)) || 1;
  const bestWT = results.reduce((b, r) => (r.avgWT < b.avgWT ? r : b)), bestTAT = results.reduce((b, r) => (r.avgTAT < b.avgTAT ? r : b));
  const metric = (value, max, best) => `<span class="metric"><span class="metric-track"><span class="metric-fill${best ? ' is-best' : ''}" style="width:${Math.max(2, (value / max) * 100)}%"></span></span><span class="num">${value.toFixed(2)}</span></span>`;
  $('compareOutput').innerHTML = '<div class="compare-head"><span class="label">Algorithm</span><span class="label">Average waiting</span><span class="label">Average turnaround</span></div>'
    + results.map(r => `<button class="compare-row" type="button" data-action="run-algorithm" data-value="${r.algorithm}"><span class="compare-name">${ALGORITHM_NAMES[r.algorithm]}${r.algorithm === 'RR' ? `<span class="label">q = ${quantum}</span>` : ''}${r === bestWT ? '<span class="label">Lowest wait</span>' : ''}</span>${metric(r.avgWT, maxWT, r === bestWT)}${metric(r.avgTAT, maxTAT, r === bestTAT)}</button>`).join('');
  $('compareCard').hidden = false;
  $('compareCard').scrollIntoView({block: 'nearest'});
}
function runAlgorithm(value) {
  selectTab('cpuTabs', value, true);
  $('quantumField').hidden = value !== 'RR';
  runScheduler();
  if (cpuResult) document.querySelector('[data-results="cpu"]').scrollIntoView({block: 'start'});
}


/* ---------- Memory management ---------- */

function runMemory() {
  let blocks, jobs;
  try { blocks = parseList($('memoryBlocks').value); } catch (e) { return notify(e.message, {fields: ['memoryBlocks']}); }
  try { jobs = parseList($('memoryProcesses').value); } catch (e) { return notify(e.message, {fields: ['memoryProcesses']}); }
  const badBlocks = !blocks.length || blocks.some(n => n <= 0), badJobs = !jobs.length || jobs.some(n => n <= 0);
  if (badBlocks || badJobs) return notify('Enter positive comma-separated block and process sizes.', {fields: [badBlocks && 'memoryBlocks', badJobs && 'memoryProcesses'].filter(Boolean)});
  const algorithm = tabValue('memoryTabs'), free = [...blocks];
  const placements = jobs.map((size, i) => {
    let ix = -1; const candidates = free.map((b, j) => ({b, j})).filter(x => x.b >= size);
    if (algorithm === 'First Fit') ix = candidates.length ? candidates[0].j : -1;
    else if (algorithm === 'Best Fit' && candidates.length) ix = candidates.reduce((a, b) => (a.b <= b.b ? a : b)).j;
    else if (algorithm === 'Worst Fit' && candidates.length) ix = candidates.reduce((a, b) => (a.b >= b.b ? a : b)).j;
    if (ix >= 0) free[ix] -= size;
    return {job: i + 1, size, block: ix, remaining: ix >= 0 ? free[ix] : null};
  });
  memoryResult = {algorithm, blocks, free, placements};
  renderMemory();
}
function renderMemory() {
  const {algorithm, blocks, free, placements} = memoryResult;
  const total = blocks.reduce((s, b) => s + b, 0), unused = free.reduce((s, b) => s + b, 0);
  const largest = Math.max(...blocks);
  $('memAllocated').textContent = `${placements.filter(p => p.block >= 0).length}/${placements.length}`;
  $('memUtilization').textContent = `${Math.round(((total - unused) / total) * 100)}%`;
  $('memFree').textContent = fmt(unused);
  $('memoryAlgorithmLabel').textContent = algorithm;
  $('memoryMap').innerHTML = blocks.map((size, b) => {
    const parts = placements.filter(p => p.block === b);
    return `<div class="block-row"><span class="block-name"><span class="mono">B${b + 1}</span><span class="label">${size}</span></span><div class="block-track" style="width:${(size / largest) * 100}%">${parts.map(p => `<span class="block-used" style="width:${(p.size / size) * 100}%" title="P${p.job} · ${p.size}">P${p.job} · ${p.size}</span>`).join('')}</div><span class="mono">${fmt(free[b])} free</span></div>`;
  }).join('');
  $('memoryTable').innerHTML = placements.map(p => `<tr><td class="num">P${p.job}</td><td class="num">${p.size}</td>${p.block >= 0 ? `<td class="num">B${p.block + 1}</td><td class="num">${blocks[p.block]}</td><td class="num">${fmt(p.remaining)}</td>` : '<td colspan="3"><span class="tag">Not allocated</span></td>'}</tr>`).join('');
  showResults('memory', true);
}


/* ---------- Page replacement ---------- */

function runPaging() {
  let refs;
  try { refs = parseList($('pageReference').value); } catch (e) { return notify(e.message, {fields: ['pageReference']}); }
  const frames = readNumber('frameCount');
  const badRefs = !refs.length || refs.some(n => n < 0), badFrames = !Number.isInteger(frames) || frames < 1;
  if (badRefs || badFrames) return notify('Enter non-negative page numbers and a positive integer frame count.', {fields: [badRefs && 'pageReference', badFrames && 'frameCount'].filter(Boolean)});
  const algorithm = tabValue('pagingTabs'), memory = [], lastUsed = new Map(), steps = [];
  let faults = 0, hits = 0, fifoPointer = 0;
  refs.forEach((page, i) => {
    let slot = memory.indexOf(page), evicted = null;
    const hit = slot >= 0;
    if (hit) hits++;
    else {
      faults++;
      if (memory.length < frames) { memory.push(page); slot = memory.length - 1; }
      else {
        let ix = 0;
        if (algorithm === 'FIFO') { ix = fifoPointer % frames; fifoPointer++; }
        else if (algorithm === 'LRU') { let oldest = Infinity; memory.forEach((v, j) => { const used = lastUsed.get(v) ?? -1; if (used < oldest) { oldest = used; ix = j; } }); }
        else { let farthest = -1; memory.forEach((v, j) => { const next = refs.slice(i + 1).indexOf(v); if (next === -1) { ix = j; farthest = Infinity; } else if (next > farthest) { farthest = next; ix = j; } }); }
        evicted = memory[ix]; memory[ix] = page; slot = ix;
      }
    }
    lastUsed.set(page, i);
    steps.push({page, frames: [...memory], hit, slot, evicted});
  });
  pagingResult = {algorithm, frames, refs, steps, faults, hits};
  renderPaging();
}
function renderPaging() {
  const {algorithm, frames, steps, faults, hits} = pagingResult, output = $('pageOutput');
  $('pageFaults').textContent = faults;
  $('pageHits').textContent = hits;
  $('pageRatio').textContent = `${Math.round((hits / steps.length) * 100)}%`;
  $('pagingAlgorithmLabel').textContent = `${algorithm} · ${frames} ${frames === 1 ? 'frame' : 'frames'}`;
  const head = `<tr><th scope="row" class="label">Reference</th>${steps.map((s, i) => `<th class="col-head" data-col="${i}">${s.page}</th>`).join('')}</tr>`;
  const rows = Array.from({length: frames}, (_, f) => `<tr><th scope="row" class="label">Frame ${f + 1}</th>${steps.map((s, i) => {
    const classes = [s.frames[f] !== undefined && 'is-filled', !s.hit && s.slot === f && 'is-new', s.slot === f && 'is-slot'].filter(Boolean).join(' ');
    return `<td class="${classes}" data-col="${i}">${s.frames[f] ?? ''}</td>`;
  }).join('')}</tr>`).join('');
  const result = `<tr><th scope="row" class="label">Result</th>${steps.map((s, i) => `<td class="is-result${s.hit ? '' : ' is-fault'}" data-col="${i}">${s.hit ? 'H' : 'F'}</td>`).join('')}</tr>`;
  output.innerHTML = `<table class="matrix"><thead>${head}</thead><tbody>${rows}${result}</tbody></table>`;
  showResults('paging', true);
  const cells = [...output.querySelectorAll('[data-col]')], heads = [...output.querySelectorAll('.col-head')];
  pagingPlayer.load(
    steps.map(s => (s.hit ? 0.35 : 1)),
    i => {
      cells.forEach(c => { const col = Number(c.dataset.col); c.classList.toggle('is-current', col === i); c.classList.toggle('is-future', col > i); });
      revealInScroller(output, heads[i]);
    },
    i => {
      const s = steps[i];
      const now = s.hit ? `Page ${s.page} · hit in frame ${s.slot + 1}` : s.evicted === null ? `Page ${s.page} · fault, loaded into frame ${s.slot + 1}` : `Page ${s.page} · fault, replaced page ${s.evicted}`;
      return {count: `Ref ${pad(i + 1)} / ${pad(steps.length)}`, now};
    },
  );
}


/* ---------- Deadlock detection ---------- */

function runDeadlock() {
  const n = readNumber('graphVertices'), text = $('graphEdges').value.trim();
  if (!Number.isInteger(n) || n < 1) return notify('Number of vertices must be a positive integer.', {fields: ['graphVertices']});
  let edges = [];
  if (text) {
    const parts = text.split(',').map(s => s.trim()).filter(Boolean).map(s => s.split(/\s*(?:->|-)\s*/));
    if (parts.some(e => e.length !== 2 || e.some(v => !/^\d+$/.test(v) || Number(v) >= n))) return notify(`Enter edges as 0-1, 1-2. Vertex labels must be from 0 to ${n - 1}.`, {fields: ['graphEdges']});
    edges = parts.map(e => e.map(Number));
  }
  const graph = Array.from({length: n}, () => []);
  edges.forEach(([a, b]) => graph[a].push(b));
  const state = Array(n).fill(0), parent = Array(n).fill(-1);
  let cycle = null;
  function dfs(v) {
    state[v] = 1;
    for (const w of graph[v]) {
      if (state[w] === 1) {
        const path = [];
        for (let x = v; x !== w; x = parent[x]) path.push(x);
        cycle = [w, ...path.reverse(), w];
        return true;
      }
      if (state[w] === 0) { parent[w] = v; if (dfs(w)) return true; }
    }
    state[v] = 2;
    return false;
  }
  for (let v = 0; v < n && !cycle; v++) if (state[v] === 0) dfs(v);
  graphResult = {n, edges, cycle};
  renderDeadlock();
}
function renderDeadlock() {
  const {n, edges, cycle} = graphResult;
  $('graphSummary').textContent = `${n} ${n === 1 ? 'vertex' : 'vertices'} · ${edges.length} ${edges.length === 1 ? 'edge' : 'edges'}`;
  $('deadlockOutput').innerHTML = cycle
    ? `<div class="notice is-error">${icon('circle-alert')}<div><strong>Cycle detected</strong><p>A directed cycle exists in the graph. In this simplified model, that indicates a possible deadlock.</p><p class="mono">${cycle.join(' → ')}</p></div></div>`
    : `<div class="notice">${icon('check')}<div><strong>No cycle detected</strong><p>No directed cycle was found in the graph.</p></div></div>`;
  showResults('deadlock', true);
  renderGraph();
}
function renderGraph() {
  const {n, edges, cycle} = graphResult, el = $('graphChart');
  const w = Math.max(el.clientWidth, 280), h = Math.round(Math.min(420, Math.max(280, w * 0.6)));
  const cx = w / 2, cy = h / 2, ring = Math.min(w, h) / 2 - 40;
  const r = n === 1 ? 18 : Math.max(6, Math.min(18, (Math.PI * ring) / n - 4));
  const pos = Array.from({length: n}, (_, i) => {
    const a = -Math.PI / 2 + (i * 2 * Math.PI) / n;
    return n === 1 ? [cx, cy] : [cx + ring * Math.cos(a), cy + ring * Math.sin(a)];
  });
  const onCycle = new Set(cycle || []), cycleEdges = new Set();
  if (cycle) cycle.slice(1).forEach((v, i) => cycleEdges.add(`${cycle[i]}-${v}`));
  const f = v => v.toFixed(1);
  const edgePaths = edges.map(([a, b]) => {
    const hot = cycleEdges.has(`${a}-${b}`), cls = `edge${hot ? ' is-cycle' : ''}`, marker = `url(#${hot ? 'arrowHot' : 'arrow'})`;
    const [x1, y1] = pos[a];
    if (a === b) {
      const ang = n === 1 ? -Math.PI / 2 : Math.atan2(y1 - cy, x1 - cx);
      const at = (d, k) => [x1 + k * Math.cos(ang + d), y1 + k * Math.sin(ang + d)];
      const [sx, sy] = at(-0.5, r), [ex, ey] = at(0.5, r + 2), [c1x, c1y] = at(-0.7, r * 3.2), [c2x, c2y] = at(0.7, r * 3.2);
      return `<path class="${cls}" d="M${f(sx)} ${f(sy)} C${f(c1x)} ${f(c1y)} ${f(c2x)} ${f(c2y)} ${f(ex)} ${f(ey)}" marker-end="${marker}"/>`;
    }
    const [x2, y2] = pos[b], len = Math.hypot(x2 - x1, y2 - y1) || 1, ux = (x2 - x1) / len, uy = (y2 - y1) / len;
    const mx = (x1 + x2) / 2 - uy * 14, my = (y1 + y2) / 2 + ux * 14;
    return `<path class="${cls}" d="M${f(x1 + ux * r)} ${f(y1 + uy * r)} Q${f(mx)} ${f(my)} ${f(x2 - ux * (r + 2))} ${f(y2 - uy * (r + 2))}" marker-end="${marker}"/>`;
  });
  const marker = (id, cls) => `<marker id="${id}" viewBox="0 0 10 10" refX="9" refY="5" markerWidth="6" markerHeight="6" orient="auto"><path class="${cls}" d="M0 0L10 5L0 10z"/></marker>`;
  const label = cycle ? `Directed graph with ${n} vertices. Cycle: ${cycle.join(' to ')}.` : `Directed graph with ${n} vertices and no cycle.`;
  el.innerHTML = `<svg width="${w}" height="${h}" viewBox="0 0 ${w} ${h}" role="img" aria-label="${label}">
    <defs>${marker('arrow', 'arrow')}${marker('arrowHot', 'arrow is-cycle')}</defs>
    ${edgePaths.join('')}
    ${pos.map(([x, y], i) => `<circle class="node${onCycle.has(i) ? ' is-cycle' : ''}" cx="${f(x)}" cy="${f(y)}" r="${f(r)}"/>${r >= 11 ? `<text class="node-label" x="${f(x)}" y="${f(y)}" text-anchor="middle" dominant-baseline="central">${i}</text>` : ''}`).join('')}
  </svg>`;
}


/* ---------- File system ---------- */

function fsNode(id) { return fileSystem.find(n => n.id === id); }
function fsPath(id) {
  const parts = [];
  for (let node = fsNode(id); node; node = node.parent === null ? null : fsNode(node.parent)) parts.unshift(node.name);
  return parts.join('/');
}
function createFSNode() {
  const name = $('fsName').value.trim(), parent = Number($('fsParent').value), type = $('fsType').value;
  if (!name) return notify('Enter a name and parent directory.', {fields: ['fsName']});
  if (name === 'Root' || name.includes('/') || name.includes('\\')) return notify('Use a simple name without path separators.', {fields: ['fsName']});
  const dir = fsNode(parent);
  if (!dir || dir.type !== 'directory') return notify('Parent directory not found. Use Root or an existing directory name.', {fields: ['fsParent']});
  if (fileSystem.some(n => n.parent === parent && n.name.toLowerCase() === name.toLowerCase())) return notify('An item with that name already exists in this directory.', {fields: ['fsName']});
  fileSystem.push({id: nextNodeId++, name, type, parent});
  $('fsName').value = '';
  $('fsName').focus();
  renderFileSystem();
}
function renderFileSystem() {
  const dirs = fileSystem.filter(n => n.type === 'directory'), files = fileSystem.length - dirs.length, subdirs = dirs.length - 1;
  $('fsParent').innerHTML = dirs.map(d => `<option value="${d.id}"${d.id === selectedDirectory ? ' selected' : ''}>${escapeHtml(fsPath(d.id))}</option>`).join('');
  $('fsCount').textContent = `${subdirs} ${subdirs === 1 ? 'directory' : 'directories'} · ${files} ${files === 1 ? 'file' : 'files'}`;
  const branch = parent => {
    const children = fileSystem.filter(n => n.parent === parent);
    return children.length ? `<div class="tree-children">${children.map(row).join('')}</div>` : '';
  };
  const row = node => (node.type === 'directory'
    ? `<div><button class="tree-row${node.id === selectedDirectory ? ' is-active' : ''}" type="button" data-dir="${node.id}" aria-pressed="${node.id === selectedDirectory}">${icon('folder')}<span>${escapeHtml(node.name)}</span>${node.id === selectedDirectory ? '<span class="tag">Target</span>' : ''}</button>${branch(node.id)}</div>`
    : `<div class="tree-row">${icon('file')}<span>${escapeHtml(node.name)}</span></div>`);
  $('filesystemTree').innerHTML = row(fileSystem[0]);
}
function selectDirectory(id) { selectedDirectory = id; renderFileSystem(); }


/* ---------- Disk scheduling ---------- */

function runDisk() {
  let requests;
  try { requests = parseList($('diskRequests').value); } catch (e) { return notify(e.message, {fields: ['diskRequests']}); }
  const head = readNumber('diskHead'), size = readNumber('diskSize'), algorithm = tabValue('diskTabs');
  const badSize = !Number.isInteger(size) || size < 2;
  const badHead = !Number.isInteger(head) || head < 0 || head >= size;
  const badRequests = !requests.length || requests.some(x => !Number.isInteger(x) || x < 0 || x >= size);
  if (badSize || badHead || badRequests) return notify('Enter requests and a head position within the disk range 0 to disk size − 1.', {fields: [badRequests && 'diskRequests', badHead && 'diskHead', badSize && 'diskSize'].filter(Boolean)});
  const order = diskOrder(requests, head, size, algorithm);
  let movement = 0;
  for (let i = 1; i < order.length; i++) movement += Math.abs(order[i] - order[i - 1]);
  diskResult = {algorithm, order, size, head, requestList: requests, movement, requests: requests.length, step: order.length - 1};
  renderDisk();
}
function diskOrder(requests, head, size, algorithm) {
  const order = [head];
  if (algorithm === 'FCFS') order.push(...requests);
  else if (algorithm === 'SSTF') {
    const remaining = [...requests];
    let current = head;
    while (remaining.length) {
      let ix = 0;
      for (let i = 1; i < remaining.length; i++) if (Math.abs(current - remaining[i]) < Math.abs(current - remaining[ix])) ix = i;
      current = remaining[ix];
      order.push(current);
      remaining.splice(ix, 1);
    }
  } else {
    // Both sweeps move toward the high end first, matching DiskScheduler.cpp with direction = 1.
    const sorted = [...requests].sort((a, b) => a - b), left = sorted.filter(x => x < head), right = sorted.filter(x => x >= head);
    order.push(...right);
    if (order[order.length - 1] !== size - 1) order.push(size - 1);
    if (algorithm === 'SCAN') order.push(...left.reverse());
    else order.push(0, ...left);
  }
  return order;
}
function renderDisk() {
  const {algorithm, order, movement, requests} = diskResult;
  $('headMovement').textContent = movement;
  $('avgSeek').textContent = fmt(movement / requests);
  $('diskRequestCount').textContent = requests;
  $('diskAlgorithmLabel').textContent = algorithm;
  $('diskSequence').innerHTML = order.map((v, i) => `<span data-i="${i}">${v}</span>`).join('<i aria-hidden="true">→</i>');
  showResults('disk', true);
  const seeks = order.map((v, i) => (i ? Math.abs(v - order[i - 1]) : 0)), longest = Math.max(1, ...seeks);
  const marks = [...$('diskSequence').querySelectorAll('span')];
  diskPlayer.load(
    seeks.map(s => s / longest),
    i => {
      diskResult.step = i;
      renderDiskChart();
      marks.forEach((m, j) => { m.classList.toggle('is-current', j === i); m.classList.toggle('is-played', j < i); });
    },
    i => ({count: `Step ${pad(i)} / ${pad(order.length - 1)}`, now: i ? `Seek ${order[i - 1]} → ${order[i]} · ${seeks[i]} tracks` : `Head starts at track ${order[0]}`}),
  );
}
function renderDiskChart() {
  const {algorithm, order, size, step} = diskResult, el = $('diskTrack');
  const w = Math.max(el.clientWidth, 280), h = 260, left = 48, right = 16, top = 24, bottom = 32;
  const x = i => left + (order.length > 1 ? (i * (w - left - right)) / (order.length - 1) : (w - left - right) / 2);
  const y = v => top + (1 - v / (size - 1)) * (h - top - bottom);
  const f = v => v.toFixed(1);
  const pts = order.map((v, i) => [x(i), y(v)]), played = pts.slice(0, step + 1), base = h - bottom;
  const path = list => list.map(([px, py], i) => `${i ? 'L' : 'M'}${f(px)} ${f(py)}`).join(' ');
  const [hx, hy] = played[played.length - 1];
  const labelled = order.length <= 20;
  el.innerHTML = `<svg width="${w}" height="${h}" viewBox="0 0 ${w} ${h}" role="img" aria-label="${algorithm} order: ${order.join(' to ')}">
    ${[size - 1, Math.round((size - 1) / 2), 0].map(v => `<text class="axis" x="${left - 12}" y="${f(y(v))}" text-anchor="end" dominant-baseline="middle">${v}</text>`).join('')}
    <path class="area" d="${path(played)} L${f(hx)} ${base} L${f(played[0][0])} ${base} Z"/>
    <path class="line-future" d="${path(pts)}"/>
    <path class="line" d="${path(played)}"/>
    ${pts.map(([px, py], i) => (i === step ? '' : `<circle class="dot${i > step ? ' is-future' : ''}" cx="${f(px)}" cy="${f(py)}" r="2.5"/>`)).join('')}
    ${labelled ? pts.map(([px, py], i) => `<text class="value${i === step ? ' is-current' : ''}" x="${f(px)}" y="${f(py - 10)}" text-anchor="middle">${order[i]}</text><text class="axis" x="${f(px)}" y="${h - 8}" text-anchor="middle">${i}</text>`).join('') : ''}
    <circle class="dot-current" cx="${f(hx)}" cy="${f(hy)}" r="4"/>
  </svg>`;
}


/* ---------- Stack ---------- */

function pushStack() {
  const raw = $('stackValue').value.trim();
  if (!raw) return notify('Enter a value.', {fields: ['stackValue']});
  if (stack.length >= STACK_CAPACITY) return notify(`Stack overflow: maximum capacity is ${STACK_CAPACITY}.`);
  stack.push(raw);
  $('stackValue').value = '';
  $('stackValue').focus();
  renderStack();
}
function popStack() {
  if (!stack.length) return notify('Stack underflow: the stack is empty.');
  const value = stack.pop();
  renderStack();
  notify(`Removed ${value} from the top of the stack.`, {tone: 'info', title: 'Popped'});
}
function renderStack() {
  $('stackSize').textContent = `${stack.length} / ${STACK_CAPACITY}`;
  $('stackOutput').innerHTML = stack.length
    ? `<div class="stack-list">${[...stack].reverse().map((v, i) => `<div class="stack-item${i === 0 ? ' is-top' : ''}"><span class="mono">${pad(stack.length - 1 - i)}</span><span>${escapeHtml(v)}</span>${i === 0 ? '<span class="label">Top</span>' : ''}</div>`).join('')}</div><div class="stack-base"><span class="label">Base</span></div>`
    : `<div class="empty">${icon('layers')}<p>The stack is empty. Push a value to begin.</p></div>`;
}


/* ---------- Wiring ---------- */

const cpuPlayer = new Player($('cpuPlayer'), 'CPU Scheduling');
const pagingPlayer = new Player($('pagingPlayer'), 'Page Replacement');
const diskPlayer = new Player($('diskPlayer'), 'Disk Scheduling');

const ACTIONS = {
  'load-sample': loadSampleProcesses,
  'compare': compareSchedulers,
  'pop': popStack,
  'delete-process': el => deleteProcess(Number(el.dataset.pid)),
  'run-algorithm': el => runAlgorithm(el.dataset.value),
};
const FORMS = {processForm: addProcess, cpuForm: runScheduler, memoryForm: runMemory, pagingForm: runPaging, deadlockForm: runDeadlock, fsForm: createFSNode, diskForm: runDisk, stackForm: pushStack};

document.addEventListener('click', e => {
  const target = e.target.closest('[data-open], .nav-item, [data-action], .toast-close');
  if (!target) return;
  if (target.matches('.toast-close')) hideToast();
  else if (target.dataset.action) ACTIONS[target.dataset.action](target);
  else openPage(target.dataset.open || target.dataset.page);
});
document.addEventListener('input', e => e.target.classList.remove('has-error'));
Object.entries(FORMS).forEach(([id, handler]) => $(id).addEventListener('submit', e => { e.preventDefault(); handler(); }));

$('gantt').addEventListener('click', e => { const seg = e.target.closest('.seg'); if (seg) cpuPlayer.jump(Number(seg.dataset.i)); });
$('pageOutput').addEventListener('click', e => { const cell = e.target.closest('[data-col]'); if (cell) pagingPlayer.jump(Number(cell.dataset.col)); });
$('diskSequence').addEventListener('click', e => { const mark = e.target.closest('[data-i]'); if (mark) diskPlayer.jump(Number(mark.dataset.i)); });
$('filesystemTree').addEventListener('click', e => { const row = e.target.closest('[data-dir]'); if (row) { selectDirectory(Number(row.dataset.dir)); $('fsName').focus(); } });
$('fsParent').addEventListener('change', e => selectDirectory(Number(e.target.value)));
$('themeToggle').addEventListener('click', toggleTheme);

initTabs('cpuTabs', value => { $('quantumField').hidden = value !== 'RR'; if (cpuResult) runScheduler(); });
initTabs('memoryTabs', () => { if (memoryResult) runMemory(); });
initTabs('pagingTabs', () => { if (pagingResult) runPaging(); });
initTabs('diskTabs', () => { if (diskResult) runDisk(); });

let resizeTimer = null;
window.addEventListener('resize', () => {
  clearTimeout(resizeTimer);
  resizeTimer = setTimeout(() => {
    if (diskResult && $('disk').classList.contains('is-active')) renderDiskChart();
    if (graphResult && $('deadlock').classList.contains('is-active')) renderGraph();
  }, 120);
});
window.addEventListener('hashchange', () => openPage(hashPage()));

if ('scrollRestoration' in history) history.scrollRestoration = 'manual';
hydrateIcons();
renderThemeToggle();
renderProcesses(); renderFileSystem(); renderStack();
openPage(hashPage() || 'dashboard');
