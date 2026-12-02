/* KernelCraft data persistence for the browser: save, load, view and clear module data in this
   browser's storage, and exchange .kcd files with the console app. The file format matches
   Persistence/PersistenceManager.cpp, so a file exported here can be imported there and back. */
'use strict';

const KCD_HEADER = 'KERNELCRAFT_DATA';
const KCD_VERSION = 1;
const STORAGE_PREFIX = 'kernelcraft-data:';

const DATA_MODULES = [
  {key: 'process', title: 'Process Management', page: 'process', icon: 'activity'},
  {key: 'cpu', title: 'CPU Scheduling', page: 'cpu', icon: 'cpu'},
  {key: 'memory', title: 'Memory Management', page: 'memory', icon: 'memory-stick'},
  {key: 'paging', title: 'Page Replacement', page: 'paging', icon: 'replace'},
  {key: 'deadlock', title: 'Deadlock Detection', page: 'deadlock', icon: 'network'},
  {key: 'filesystem', title: 'File System', page: 'filesystem', icon: 'folder-tree'},
  {key: 'disk', title: 'Disk Scheduling', page: 'disk', icon: 'hard-drive'},
];
const MODULE_INFO = Object.fromEntries(DATA_MODULES.map(m => [m.key, m]));

// Tab values in this UI and their codes in the file format.
const ALGORITHM_CODES = {
  cpu: {FCFS: 'FCFS', SJF: 'SJF', Priority: 'PRIORITY', RR: 'RR'},
  memory: {'First Fit': 'FIRST_FIT', 'Best Fit': 'BEST_FIT', 'Worst Fit': 'WORST_FIT'},
  paging: {FIFO: 'FIFO', LRU: 'LRU', Optimal: 'OPTIMAL'},
  disk: {FCFS: 'FCFS', SSTF: 'SSTF', SCAN: 'SCAN', 'C-SCAN': 'C-SCAN'},
};
const toCode = (module, value) => ALGORITHM_CODES[module][value] || 'NONE';
const fromCode = (module, code) => Object.keys(ALGORITHM_CODES[module]).find(k => ALGORITHM_CODES[module][k] === code) || null;

let viewedModule = 'process';


/* ---------- File format ---------- */

// Strings are single tokens: '%', whitespace and control characters become %XX (UTF-8 bytes).
function encodeToken(text) {
  return [...String(text)].map(c => {
    const code = c.charCodeAt(0);
    return c === '%' || code <= 0x20 || code === 0x7F || /\s/.test(c) ? encodeURIComponent(c) : c;
  }).join('');
}
function decodeToken(token) {
  if (/%(?![0-9A-Fa-f]{2})/.test(token)) throw new Error('badly escaped text');
  try { return token.replace(/(?:%[0-9A-Fa-f]{2})+/g, m => decodeURIComponent(m)); }
  catch (e) { throw new Error('badly escaped text'); }
}
function kcdTimestamp(date = new Date()) {
  const p = n => String(n).padStart(2, '0');
  return `${date.getFullYear()}-${p(date.getMonth() + 1)}-${p(date.getDate())}T${p(date.getHours())}:${p(date.getMinutes())}:${p(date.getSeconds())}`;
}
function displayTime(savedAt) { return String(savedAt || '').replace('T', ' '); }

function serializeSection(s) {
  const lines = [`MODULE ${s.module}`, `SAVED ${s.savedAt}`];
  const proc = p => `PROCESS ${p.pid} ${encodeToken(p.name)} ${p.arrival} ${p.burst} ${p.priority} ${encodeToken(p.status)}`;
  const list = (key, values) => [key, values.length, ...values].join(' ');
  switch (s.module) {
    case 'process': lines.push(...s.processes.map(proc)); break;
    case 'cpu': lines.push(`ALGORITHM ${s.algorithm}`, `QUANTUM ${s.quantum}`, ...s.processes.map(proc)); break;
    case 'memory':
      lines.push(`ALGORITHM ${s.algorithm}`, list('BLOCKS', s.blocks), list('PROCESSES', s.processes));
      if (s.allocation.length) lines.push(list('ALLOCATION', s.allocation));
      break;
    case 'paging': lines.push(`ALGORITHM ${s.algorithm}`, `FRAMES ${s.frames}`, list('REFERENCES', s.references)); break;
    case 'deadlock': lines.push(`VERTICES ${s.vertices}`, ...s.edges.map(([a, b]) => `EDGE ${a} ${b}`)); break;
    case 'filesystem': lines.push(...s.nodes.map(n => `NODE ${n.directory ? 'DIR' : 'FILE'} ${encodeToken(n.name)} ${encodeToken(n.parent)}`)); break;
    case 'disk': lines.push(`ALGORITHM ${s.algorithm}`, `HEAD ${s.head}`, `SIZE ${s.size}`, `DIRECTION ${s.direction}`, list('REQUESTS', s.requests)); break;
  }
  lines.push('END');
  return `${lines.join('\n')}\n`;
}
function serializeKcd(sections) { return `${KCD_HEADER} ${KCD_VERSION}\n${sections.map(serializeSection).join('')}`; }

function emptySnapshot(module) {
  return {
    process: {module, processes: []},
    cpu: {module, algorithm: 'NONE', quantum: 0, processes: []},
    memory: {module, algorithm: 'NONE', blocks: [], processes: [], allocation: []},
    paging: {module, algorithm: 'NONE', frames: 0, references: []},
    deadlock: {module, vertices: 0, edges: []},
    filesystem: {module, nodes: []},
    disk: {module, algorithm: 'NONE', head: 0, size: 0, direction: 1, requests: []},
  }[module];
}

const REQUIRED_FIELDS = {cpu: ['ALGORITHM', 'QUANTUM'], memory: ['ALGORITHM', 'BLOCKS', 'PROCESSES'], paging: ['ALGORITHM', 'FRAMES', 'REFERENCES'], deadlock: ['VERTICES'], disk: ['ALGORITHM', 'HEAD', 'SIZE', 'DIRECTION', 'REQUESTS']};

// Parses one or more module sections. Throws an Error naming the file and line on bad input.
function parseKcd(text, source) {
  const lines = String(text).split(/\r?\n/), sections = [], seenModules = new Set();
  let lineNumber = 0, headerSeen = false, current = null, seenFields = new Set();
  const fail = message => { throw new Error(`${source}, line ${lineNumber}: ${message}`); };
  const int = (token, what) => (/^-?\d+$/.test(token) && Math.abs(Number(token)) <= 2147483647 ? Number(token) : fail(`${what} "${token}" is not a whole number`));
  const num = (token, what) => (/^-?\d+(\.\d+)?$/.test(token) ? Number(token) : fail(`${what} "${token}" is not a number`));
  const expect = (t, count) => { if (t.length !== count) fail(`${t[0]} expects ${count - 1} value(s)`); };
  const decode = token => { try { return decodeToken(token); } catch (e) { return fail(e.message); } };
  const list = (t, parse) => {
    if (t.length < 2 || !/^\d+$/.test(t[1])) fail(`${t[0]} must start with a count`);
    if (t.length !== Number(t[1]) + 2) fail(`${t[0]} says ${t[1]} values but has ${t.length - 2}`);
    return t.slice(2).map(v => parse(v, 'value'));
  };
  const proc = t => {
    expect(t, 7);
    return {pid: int(t[1], 'PID'), name: decode(t[2]), arrival: num(t[3], 'arrival time'), burst: num(t[4], 'burst time'), priority: num(t[5], 'priority'), status: decode(t[6])};
  };

  for (const raw of lines) {
    lineNumber++;
    const t = raw.trim().split(/[ \t]+/).filter(Boolean);
    if (!t.length || t[0][0] === '#') continue;

    if (!headerSeen) {
      if (t[0] !== KCD_HEADER || t.length !== 2 || !/^\d+$/.test(t[1])) fail('not a KernelCraft data file (it must start with "KERNELCRAFT_DATA 1")');
      if (Number(t[1]) !== KCD_VERSION) fail(`format version ${t[1]} is not supported; this version reads version 1`);
      headerSeen = true;
      continue;
    }
    if (!current) {
      if (t[0] !== 'MODULE' || t.length !== 2) fail(`expected "MODULE <name>" but found "${t[0]}"`);
      if (!MODULE_INFO[t[1]]) fail(`unknown module "${t[1]}"`);
      if (seenModules.has(t[1])) fail(`module "${t[1]}" appears more than once`);
      seenModules.add(t[1]);
      current = emptySnapshot(t[1]);
      seenFields = new Set();
      continue;
    }

    const key = t[0], m = current.module;
    if (key === 'MODULE') fail(`MODULE ${t[1] || ''} starts before END of ${m}`);
    if (key === 'END') {
      if (!seenFields.has('SAVED')) fail(`${m} is missing its SAVED time`);
      for (const field of REQUIRED_FIELDS[m] || []) if (!seenFields.has(field)) fail(`${m} is missing ${field}`);
      const error = validateSnapshot(current);
      if (error) fail(`${MODULE_INFO[m].title} data is invalid: ${error}`);
      sections.push(current);
      current = null;
      continue;
    }
    if (!['PROCESS', 'EDGE', 'NODE'].includes(key)) {
      if (seenFields.has(key)) fail(`${key} appears twice in ${m}`);
      seenFields.add(key);
    }

    if (key === 'SAVED') { expect(t, 2); current.savedAt = t[1]; }
    else if (key === 'PROCESS' && (m === 'process' || m === 'cpu')) current.processes.push(proc(t));
    else if (key === 'ALGORITHM' && ['cpu', 'memory', 'paging', 'disk'].includes(m)) { expect(t, 2); current.algorithm = t[1]; }
    else if (key === 'QUANTUM' && m === 'cpu') { expect(t, 2); current.quantum = int(t[1], 'quantum'); }
    else if (key === 'BLOCKS' && m === 'memory') current.blocks = list(t, num);
    else if (key === 'PROCESSES' && m === 'memory') current.processes = list(t, num);
    else if (key === 'ALLOCATION' && m === 'memory') current.allocation = list(t, int);
    else if (key === 'FRAMES' && m === 'paging') { expect(t, 2); current.frames = int(t[1], 'frame count'); }
    else if (key === 'REFERENCES' && m === 'paging') current.references = list(t, num);
    else if (key === 'VERTICES' && m === 'deadlock') { expect(t, 2); current.vertices = int(t[1], 'vertex count'); }
    else if (key === 'EDGE' && m === 'deadlock') { expect(t, 3); current.edges.push([int(t[1], 'vertex'), int(t[2], 'vertex')]); }
    else if (key === 'NODE' && m === 'filesystem') {
      expect(t, 4);
      if (t[1] !== 'DIR' && t[1] !== 'FILE') fail('NODE type must be DIR or FILE');
      current.nodes.push({directory: t[1] === 'DIR', name: decode(t[2]), parent: decode(t[3])});
    }
    else if (key === 'HEAD' && m === 'disk') { expect(t, 2); current.head = int(t[1], 'head position'); }
    else if (key === 'SIZE' && m === 'disk') { expect(t, 2); current.size = int(t[1], 'disk size'); }
    else if (key === 'DIRECTION' && m === 'disk') { expect(t, 2); current.direction = int(t[1], 'direction'); }
    else if (key === 'REQUESTS' && m === 'disk') current.requests = list(t, int);
    else fail(`unknown field "${key}" for module ${m}`);
  }

  if (!headerSeen) throw new Error(`${source}: the file is empty`);
  if (current) throw new Error(`${source}: the file ends before END of module ${current.module}; it may be incomplete or damaged`);
  if (!sections.length) throw new Error(`${source}: the file contains no module data`);
  return sections;
}

// The browser's own input rules (the console's are stricter; see PersistenceManager.cpp).
function validateSnapshot(s) {
  const procs = list => {
    if (!list.length) return 'it contains no processes';
    const pids = new Set();
    for (const p of list) {
      if (!Number.isInteger(p.pid) || p.pid < 0) return `PID ${p.pid} must be a non-negative whole number`;
      if (pids.has(p.pid)) return `PID ${p.pid} appears more than once`;
      pids.add(p.pid);
      if (!String(p.name).trim()) return `process P${p.pid} has no name`;
      if (!(p.arrival >= 0)) return `process P${p.pid}: arrival time must be 0 or greater`;
      if (!(p.burst > 0)) return `process P${p.pid}: burst time must be greater than 0`;
      if (!(p.priority >= 0)) return `process P${p.pid}: priority must be 0 or greater`;
      if (!String(p.status).trim()) return `process P${p.pid} has no status`;
    }
    return '';
  };
  const algorithms = {cpu: ['NONE', 'FCFS', 'SJF', 'PRIORITY', 'RR'], memory: ['NONE', 'FIRST_FIT', 'BEST_FIT', 'WORST_FIT'], paging: ['NONE', 'FIFO', 'LRU', 'OPTIMAL'], disk: ['NONE', 'FCFS', 'SSTF', 'SCAN', 'C-SCAN']};
  if (algorithms[s.module] && !algorithms[s.module].includes(s.algorithm)) return `unknown algorithm "${s.algorithm}"`;

  switch (s.module) {
    case 'process': return procs(s.processes);
    case 'cpu':
      if (s.quantum < 0 || (s.algorithm === 'RR' && s.quantum <= 0)) return 'time quantum must be a positive whole number';
      return procs(s.processes);
    case 'memory':
      if (!s.blocks.length || s.blocks.some(n => n <= 0)) return 'memory block sizes must be positive and there must be at least one';
      if (!s.processes.length || s.processes.some(n => n <= 0)) return 'process sizes must be positive and there must be at least one';
      if (s.allocation.length && (s.allocation.length !== s.processes.length || s.allocation.some(b => b < 0 || b > s.blocks.length))) return 'allocation list does not match the blocks and processes';
      return '';
    case 'paging':
      if (!s.references.length || s.references.some(n => n < 0)) return 'the reference string must be non-empty with page numbers of 0 or greater';
      if (s.frames < 1) return 'number of frames must be positive';
      return '';
    case 'deadlock':
      if (s.vertices < 1) return 'number of vertices must be positive';
      if (s.edges.some(e => e.some(v => v < 0 || v >= s.vertices))) return `an edge uses a vertex outside 0 to ${s.vertices - 1}`;
      return '';
    case 'filesystem': {
      if (!s.nodes.length) return 'it contains no files or directories';
      const dirs = new Set(['Root']), names = new Set();
      for (const n of s.nodes) {
        if (!n.name.trim() || n.name === 'Root' || /[\\/]/.test(n.name)) return `"${n.name}" is not a valid name`;
        if (!dirs.has(n.parent)) return `parent directory ${n.parent} of "${n.name}" is missing or listed after it`;
        const sibling = `${n.parent}\u0000${n.name.toLowerCase()}`;
        if (names.has(sibling)) return `"${n.name}" appears twice in ${n.parent}`;
        names.add(sibling);
        if (n.directory) dirs.add(`${n.parent}/${n.name}`);
      }
      return '';
    }
    case 'disk':
      if (s.size < 2) return 'disk size must be at least 2';
      if (s.head < 0 || s.head >= s.size) return 'head position must be within the disk';
      if (!s.requests.length || s.requests.length > 10000) return 'there must be between 1 and 10000 requests';
      if (s.requests.some(r => r < 0 || r >= s.size)) return 'every request must be between 0 and disk size − 1';
      if (s.direction !== 0 && s.direction !== 1) return 'direction must be 0 (left) or 1 (right)';
      return '';
  }
  return 'unknown module';
}

function describeSnapshot(s) {
  const n = (count, one, many) => `${count} ${count === 1 ? one : many}`;
  const alg = code => (code === 'NONE' ? 'no algorithm run' : code);
  switch (s.module) {
    case 'process': return n(s.processes.length, 'process', 'processes');
    case 'cpu': return `${n(s.processes.length, 'process', 'processes')}, ${alg(s.algorithm)}${s.algorithm === 'RR' ? ` (q=${s.quantum})` : ''}`;
    case 'memory': return `${n(s.blocks.length, 'block', 'blocks')}, ${n(s.processes.length, 'process', 'processes')}, ${alg(s.algorithm)}`;
    case 'paging': return `${n(s.references.length, 'reference', 'references')}, ${n(s.frames, 'frame', 'frames')}, ${alg(s.algorithm)}`;
    case 'deadlock': return `${n(s.vertices, 'vertex', 'vertices')}, ${n(s.edges.length, 'edge', 'edges')}`;
    case 'filesystem': {
      const dirs = s.nodes.filter(x => x.directory).length;
      return `${n(dirs, 'directory', 'directories')}, ${n(s.nodes.length - dirs, 'file', 'files')}`;
    }
    case 'disk': return `${n(s.requests.length, 'request', 'requests')}, head ${s.head}, ${alg(s.algorithm)}`;
  }
  return '';
}

// True when two snapshots hold the same data, ignoring when they were saved.
function sameData(a, b) { return serializeSection({...a, savedAt: '-'}) === serializeSection({...b, savedAt: '-'}); }


/* ---------- Active data (what this tab is working with) ---------- */

function captureActive(key) {
  const copyProcess = p => ({pid: p.pid, name: p.name, arrival: p.arrival, burst: p.burst, priority: p.priority, status: p.status});
  switch (key) {
    case 'process':
      return processes.length ? {module: key, processes: processes.map(copyProcess)} : null;
    case 'cpu': {
      if (!processes.length) return null;
      // The quantum only means something for Round Robin, so it is 0 otherwise (as in the console).
      const algorithm = cpuResult ? toCode('cpu', cpuResult.algorithm) : 'NONE';
      return {module: key, algorithm, quantum: algorithm === 'RR' ? cpuResult.quantum : 0, processes: processes.map(copyProcess)};
    }
    case 'memory':
      if (!memoryResult) return null;
      return {module: key, algorithm: toCode('memory', memoryResult.algorithm), blocks: [...memoryResult.blocks], processes: memoryResult.placements.map(p => p.size), allocation: memoryResult.placements.map(p => p.block + 1)};
    case 'paging':
      return pagingResult ? {module: key, algorithm: toCode('paging', pagingResult.algorithm), frames: pagingResult.frames, references: [...pagingResult.refs]} : null;
    case 'deadlock':
      return graphResult ? {module: key, vertices: graphResult.n, edges: graphResult.edges.map(e => [...e])} : null;
    case 'filesystem': {
      if (fileSystem.length < 2) return null;
      const nodes = [];
      const walk = (parentId, path) => fileSystem.filter(n => n.parent === parentId).forEach(n => {
        nodes.push({directory: n.type === 'directory', name: n.name, parent: path});
        if (n.type === 'directory') walk(n.id, `${path}/${n.name}`);
      });
      walk(0, 'Root');
      return {module: key, nodes};
    }
    case 'disk':
      return diskResult ? {module: key, algorithm: toCode('disk', diskResult.algorithm), head: diskResult.head, size: diskResult.size, direction: 1, requests: [...diskResult.requestList]} : null;
  }
  return null;
}

// Replaces this tab's data for one module. The snapshot was validated when it was parsed.
function applySnapshot(s) {
  const notes = [];
  switch (s.module) {
    case 'process':
      processes = s.processes.map(p => ({...p}));
      processesChanged();
      break;
    case 'cpu':
      processes = s.processes.map(p => ({...p}));
      renderProcesses();
      resetCPU();
      if (s.quantum > 0) $('quantum').value = s.quantum;
      if (fromCode('cpu', s.algorithm)) {
        selectTab('cpuTabs', fromCode('cpu', s.algorithm), true);
        $('quantumField').hidden = s.algorithm !== 'RR';
        runScheduler();
      }
      break;
    case 'memory':
      $('memoryBlocks').value = s.blocks.join(', ');
      $('memoryProcesses').value = s.processes.join(', ');
      if (fromCode('memory', s.algorithm)) selectTab('memoryTabs', fromCode('memory', s.algorithm), true);
      else notes.push(`no algorithm was saved, so ${tabValue('memoryTabs')} was used`);
      runMemory();
      break;
    case 'paging':
      $('pageReference').value = s.references.join(' ');
      $('frameCount').value = s.frames;
      if (fromCode('paging', s.algorithm)) selectTab('pagingTabs', fromCode('paging', s.algorithm), true);
      else notes.push(`no algorithm was saved, so ${tabValue('pagingTabs')} was used`);
      runPaging();
      break;
    case 'deadlock':
      $('graphVertices').value = s.vertices;
      $('graphEdges').value = s.edges.map(([a, b]) => `${a}-${b}`).join(', ');
      runDeadlock();
      break;
    case 'filesystem': {
      const ids = new Map([['Root', 0]]);
      fileSystem = [{id: 0, name: 'Root', type: 'directory', parent: null}];
      nextNodeId = 1;
      for (const n of s.nodes) {
        const id = nextNodeId++;
        fileSystem.push({id, name: n.name, type: n.directory ? 'directory' : 'file', parent: ids.get(n.parent)});
        if (n.directory) ids.set(`${n.parent}/${n.name}`, id);
      }
      selectedDirectory = 0;
      renderFileSystem();
      break;
    }
    case 'disk':
      $('diskRequests').value = s.requests.join(' ');
      $('diskHead').value = s.head;
      $('diskSize').value = s.size;
      if (fromCode('disk', s.algorithm)) selectTab('diskTabs', fromCode('disk', s.algorithm), true);
      else notes.push(`no algorithm was saved, so ${tabValue('diskTabs')} was used`);
      if (s.direction === 0) notes.push('the console saved a left-first sweep; this page always sweeps right first');
      runDisk();
      break;
  }
  return notes;
}


/* ---------- Saved data (browser storage) ---------- */

function storage() {
  try { return window.localStorage; }
  catch (e) { throw new Error('Browser storage is unavailable here (private browsing or blocked site data).'); }
}
function storageAvailable() { try { storage().getItem(`${STORAGE_PREFIX}check`); return true; } catch (e) { return false; } }

// {state: 'none'} | {state: 'saved', snapshot} | {state: 'damaged', error}
function readSaved(key) {
  let text;
  try { text = storage().getItem(STORAGE_PREFIX + key); } catch (e) { return {state: 'damaged', error: e.message}; }
  if (text === null) return {state: 'none'};
  try {
    const sections = parseKcd(text, `saved ${MODULE_INFO[key].title} data`);
    if (sections.length !== 1 || sections[0].module !== key) throw new Error(`the saved entry does not contain ${MODULE_INFO[key].title} data`);
    return {state: 'saved', snapshot: sections[0]};
  } catch (e) {
    return {state: 'damaged', error: e.message};
  }
}
function writeSaved(snapshot) {
  try { storage().setItem(STORAGE_PREFIX + snapshot.module, serializeKcd([snapshot])); }
  catch (e) {
    throw new Error(e && e.name === 'QuotaExceededError' ? 'browser storage is full' : e.message || 'browser storage refused the write');
  }
}
function removeSaved(key) { storage().removeItem(STORAGE_PREFIX + key); }

function moduleState(key) {
  const active = captureActive(key), saved = readSaved(key);
  const unsaved = Boolean(active) && (saved.state !== 'saved' || !sameData(active, saved.snapshot));
  return {key, info: MODULE_INFO[key], active, saved, unsaved};
}


/* ---------- Confirmation dialog ---------- */

// Resolves true when the person confirms. typeToConfirm makes them type a word first.
function confirmDialog({label, title, message, items = [], confirmText, danger = false, typeToConfirm = ''}) {
  const dialog = $('confirmDialog');
  $('confirmLabel').textContent = label;
  $('confirmTitle').textContent = title;
  $('confirmMessage').textContent = message;
  $('confirmItems').innerHTML = items.map(item => `<li>${escapeHtml(item)}</li>`).join('');
  $('confirmItems').hidden = !items.length;
  const accept = $('confirmAccept'), typed = $('confirmTyped');
  accept.innerHTML = `${danger ? icon('trash-2') : ''}${escapeHtml(confirmText)}`;
  $('confirmTypeField').hidden = !typeToConfirm;
  $('confirmTypeLabel').textContent = `Type ${typeToConfirm} to confirm`;
  typed.value = '';
  accept.disabled = Boolean(typeToConfirm);
  typed.oninput = () => { accept.disabled = typed.value.trim() !== typeToConfirm; };
  dialog.showModal();
  (typeToConfirm ? typed : $('confirmCancel')).focus();

  // Settle from the buttons and keys directly rather than waiting for the dialog's
  // close event, which some browsers deliver late (or not at all in a hidden tab).
  return new Promise(resolve => {
    let settled = false;
    const finish = value => {
      if (settled) return;
      settled = true;
      accept.onclick = $('confirmCancel').onclick = dialog.oncancel = dialog.onclose = $('confirmForm').onsubmit = null;
      if (dialog.open) dialog.close();
      resolve(value);
    };
    accept.onclick = () => { if (!accept.disabled) finish(true); };
    $('confirmCancel').onclick = () => finish(false);
    $('confirmForm').onsubmit = e => { e.preventDefault(); if (!accept.disabled) finish(true); }; // Enter in the CLEAR field
    dialog.oncancel = e => { e.preventDefault(); finish(false); };                                // Escape
    dialog.onclose = () => finish(false);
  });
}


/* ---------- Actions ---------- */

function reportResults(verb, results) {
  const failed = results.filter(r => !r.ok), done = results.length - failed.length;
  if (!failed.length) notify(results.length === 1 ? results[0].message : `${verb} ${done} modules.`, {tone: 'info', title: verb});
  else notify(`${verb} ${done} of ${results.length}. ${failed.map(r => r.message).join(' ')}`, {title: `${verb} incomplete`});
  renderPersistence();
}

function saveModule(key) {
  const active = captureActive(key), title = MODULE_INFO[key].title;
  if (!active) return {ok: false, message: `${title} has no active data to save.`};
  const error = validateSnapshot(active);
  if (error) return {ok: false, message: `${title} was not saved: ${error}.`};
  try { writeSaved({...active, savedAt: kcdTimestamp()}); }
  catch (e) { return {ok: false, message: `${title} was not saved: ${e.message}.`}; }
  return {ok: true, message: `${title} saved (${describeSnapshot(active)}).`};
}

function loadModule(key) {
  const saved = readSaved(key), title = MODULE_INFO[key].title;
  if (saved.state === 'none') return {ok: false, message: `No saved data for ${title}.`};
  if (saved.state === 'damaged') return {ok: false, message: `Saved ${title} data is damaged: ${saved.error}. Active data was not changed.`};
  const notes = applySnapshot(saved.snapshot);
  return {ok: true, message: `${title} loaded (${describeSnapshot(saved.snapshot)}, saved ${displayTime(saved.snapshot.savedAt)})${notes.length ? `; ${notes.join('; ')}` : ''}.`};
}

async function persistSave(key) {
  const state = moduleState(key);
  if (!state.active) return notify(`${state.info.title} has no active data to save. Run or enter something in that module first.`);
  const identical = state.saved.state === 'saved' && sameData(state.active, state.saved.snapshot);
  if (state.saved.state !== 'none' && !identical) {
    const ok = await confirmDialog({
      label: 'Overwrite saved data', title: `Replace saved ${state.info.title}?`,
      message: 'The saved copy will be replaced by what is active in this tab.',
      items: [`Saved: ${state.saved.state === 'saved' ? `${describeSnapshot(state.saved.snapshot)} (${displayTime(state.saved.snapshot.savedAt)})` : 'damaged entry'}`, `Active: ${describeSnapshot(state.active)}`],
      confirmText: 'Overwrite saved copy',
    });
    if (!ok) return;
  }
  reportResults('Saved', [saveModule(key)]);
}

async function persistLoad(key) {
  const state = moduleState(key);
  if (state.saved.state !== 'saved') return reportResults('Loaded', [loadModule(key)]);
  if (state.active && !sameData(state.active, state.saved.snapshot)) {
    const ok = await confirmDialog({
      label: 'Replace active data', title: `Load saved ${state.info.title}?`,
      message: state.unsaved ? 'The active data has changes that are not saved. Loading replaces them.' : 'Loading replaces the active data in this tab.',
      items: [`Active: ${describeSnapshot(state.active)}`, `Saved: ${describeSnapshot(state.saved.snapshot)} (${displayTime(state.saved.snapshot.savedAt)})`],
      confirmText: 'Replace active data',
    });
    if (!ok) return;
  }
  reportResults('Loaded', [loadModule(key)]);
}

async function persistClear(key) {
  const state = moduleState(key);
  if (state.saved.state === 'none') return notify(`No saved data for ${state.info.title}; nothing to clear.`, {tone: 'info', title: 'Nothing to clear'});
  const ok = await confirmDialog({
    label: 'Delete saved data', title: `Clear saved ${state.info.title}?`,
    message: 'This permanently deletes the saved copy from this browser. Active data in this tab is not affected.',
    items: [state.saved.state === 'saved' ? `${describeSnapshot(state.saved.snapshot)} (${displayTime(state.saved.snapshot.savedAt)})` : 'Damaged saved entry'],
    confirmText: 'Delete saved data', danger: true,
  });
  if (!ok) return;
  try { removeSaved(key); } catch (e) { return notify(`Could not clear ${state.info.title}: ${e.message}`); }
  reportResults('Cleared', [{ok: true, message: `Saved data for ${state.info.title} cleared. Active data was not changed.`}]);
}

async function persistSaveAll() {
  const states = DATA_MODULES.map(m => moduleState(m.key)).filter(s => s.active);
  if (!states.length) return notify('No module has active data to save yet.', {tone: 'info', title: 'Nothing to save'});
  const overwrites = states.filter(s => s.saved.state !== 'none' && !(s.saved.state === 'saved' && sameData(s.active, s.saved.snapshot)));
  if (overwrites.length) {
    const ok = await confirmDialog({
      label: 'Save all', title: `Save ${states.length} ${states.length === 1 ? 'module' : 'modules'}?`,
      message: 'These saved copies will be replaced by the active data:',
      items: overwrites.map(s => s.info.title),
      confirmText: 'Save and overwrite',
    });
    if (!ok) return;
  }
  reportResults('Saved', states.map(s => saveModule(s.key)));
}

async function persistLoadAll() {
  const states = DATA_MODULES.map(m => moduleState(m.key)).filter(s => s.saved.state !== 'none');
  if (!states.length) return notify('There is no saved data in this browser yet.', {tone: 'info', title: 'Nothing to load'});
  const replaced = states.filter(s => s.active && !(s.saved.state === 'saved' && sameData(s.active, s.saved.snapshot)));
  if (replaced.length) {
    const ok = await confirmDialog({
      label: 'Load all', title: 'Replace active data?',
      message: 'Loading replaces the active data of these modules:',
      items: replaced.map(s => `${s.info.title}${s.unsaved ? ' (has unsaved changes)' : ''}`),
      confirmText: 'Load and replace',
    });
    if (!ok) return;
  }
  // Process Management and CPU Scheduling share one process list here; CPU loads last.
  reportResults('Loaded', states.map(s => loadModule(s.key)));
}

async function persistClearAll() {
  const saved = DATA_MODULES.filter(m => readSaved(m.key).state !== 'none');
  if (!saved.length) return notify('There is no saved data to clear.', {tone: 'info', title: 'Nothing to clear'});
  const ok = await confirmDialog({
    label: 'Delete all saved data', title: 'Clear all saved data?',
    message: 'This permanently deletes every saved module from this browser. Active data in this tab is not affected.',
    items: saved.map(m => m.title), confirmText: 'Delete all saved data', danger: true, typeToConfirm: 'CLEAR',
  });
  if (!ok) return;
  const results = saved.map(m => {
    try { removeSaved(m.key); return {ok: true, message: `${m.title} cleared.`}; }
    catch (e) { return {ok: false, message: `${m.title}: ${e.message}.`}; }
  });
  reportResults('Cleared', results);
}

function persistExport() {
  const sections = DATA_MODULES.map(m => readSaved(m.key)).filter(r => r.state === 'saved').map(r => r.snapshot);
  if (!sections.length) return notify('There is no valid saved data to export. Save some modules first.', {tone: 'info', title: 'Nothing to export'});
  const url = URL.createObjectURL(new Blob([serializeKcd(sections)], {type: 'text/plain'}));
  const link = document.createElement('a');
  link.href = url;
  link.download = `kernelcraft-data-${kcdTimestamp().slice(0, 10)}.kcd`;
  document.body.appendChild(link);
  link.click();
  link.remove();
  setTimeout(() => URL.revokeObjectURL(url), 1000);
  notify(`Exported ${sections.length} saved ${sections.length === 1 ? 'module' : 'modules'} to ${link.download}.`, {tone: 'info', title: 'Exported'});
}

function setBusy(button, busy, label) {
  button.disabled = busy;
  button.classList.toggle('is-busy', busy);
  if (busy) { button.dataset.idle = button.innerHTML; button.innerHTML = `${icon('loader-circle', 'spin')}${escapeHtml(label)}`; }
  else if (button.dataset.idle) button.innerHTML = button.dataset.idle;
}

async function persistImport(file) {
  const button = $('importButton');
  setBusy(button, true, 'Importing…');
  let sections;
  try {
    sections = parseKcd(await file.text(), file.name);
  } catch (e) {
    setBusy(button, false);
    return notify(`${e.message}. Nothing was imported.`, {title: 'Import failed'});
  }
  setBusy(button, false);
  const overwrites = sections.filter(s => readSaved(s.module).state !== 'none');
  if (overwrites.length) {
    const ok = await confirmDialog({
      label: 'Import', title: `Import ${sections.length} ${sections.length === 1 ? 'module' : 'modules'}?`,
      message: 'These modules already have saved data in this browser. Importing replaces those saved copies (active data is not changed):',
      items: overwrites.map(s => MODULE_INFO[s.module].title), confirmText: 'Import and overwrite',
    });
    if (!ok) return;
  }
  const results = sections.map(s => {
    try { writeSaved(s); return {ok: true, message: `${MODULE_INFO[s.module].title} imported.`}; }
    catch (e) { return {ok: false, message: `${MODULE_INFO[s.module].title}: ${e.message}.`}; }
  });
  viewedModule = sections[0].module;
  if (results.some(r => !r.ok)) return reportResults('Imported', results);
  notify(`Imported ${results.length} ${results.length === 1 ? 'module' : 'modules'} as saved data. Load them to make them active.`, {tone: 'info', title: 'Imported'});
  renderPersistence();
}


/* ---------- Rendering ---------- */

function renderPersistence() {
  const available = storageAvailable();
  $('storageNotice').hidden = available;
  const states = DATA_MODULES.map(m => moduleState(m.key));
  const savedCount = states.filter(s => s.saved.state === 'saved').length;

  $('persistSummary').textContent = `${states.filter(s => s.active).length} active · ${savedCount} saved · ${states.filter(s => s.unsaved).length} unsaved`;
  $('saveAllButton').disabled = !available || !states.some(s => s.active);
  $('loadAllButton').disabled = !states.some(s => s.saved.state !== 'none');
  $('clearAllButton').disabled = !states.some(s => s.saved.state !== 'none');
  $('exportButton').disabled = !savedCount;

  $('persistTable').innerHTML = states.map(s => {
    const activeCell = s.active
      ? `<span class="cell-stack"><span>${escapeHtml(describeSnapshot(s.active))}</span>${s.unsaved ? '<span class="tag is-strong">Unsaved changes</span>' : '<span class="tag">Matches saved</span>'}</span>`
      : '<span class="muted">Empty</span>';
    const savedCell = s.saved.state === 'saved' ? escapeHtml(describeSnapshot(s.saved.snapshot))
      : s.saved.state === 'damaged' ? '<span class="tag is-error">Damaged</span>' : '<span class="muted">Nothing saved</span>';
    const when = s.saved.state === 'saved' ? escapeHtml(displayTime(s.saved.snapshot.savedAt)) : '—';
    const button = (action, iconName, text, enabled) => `<button class="btn btn-ghost" type="button" data-action="${action}" data-module="${s.key}"${enabled ? '' : ' disabled'} aria-label="${text} ${s.info.title}">${icon(iconName)}${text}</button>`;
    return `<tr${s.key === viewedModule ? ' class="is-active"' : ''}>
      <td><button class="persist-module" type="button" data-open="${s.info.page}">${icon(s.info.icon)}<span>${s.info.title}</span></button></td>
      <td>${activeCell}</td><td>${savedCell}</td><td class="num">${when}</td>
      <td class="end"><span class="row-actions">${button('persist-save', 'save', 'Save', available && s.active)}${button('persist-load', 'folder-open', 'Load', s.saved.state !== 'none')}${button('persist-view', 'eye', 'View', s.saved.state !== 'none')}${button('persist-clear', 'trash-2', 'Clear', s.saved.state !== 'none')}</span></td>
    </tr>`;
  }).join('');

  renderSavedView(states.find(s => s.key === viewedModule));
}

function renderSavedView(state) {
  $('viewTabs').querySelectorAll('.tab').forEach(t => {
    const on = t.dataset.value === state.key;
    t.setAttribute('aria-selected', String(on));
    t.tabIndex = on ? 0 : -1;
  });
  const out = $('savedView'), title = state.info.title;
  $('viewLabel').textContent = title;

  if (state.saved.state === 'none') {
    out.innerHTML = `<div class="empty">${icon('database')}<p>Nothing saved for ${title} in this browser yet.</p>${state.active ? `<div class="actions"><button class="btn btn-secondary" type="button" data-action="persist-save" data-module="${state.key}">${icon('save')}Save active data</button></div>` : ''}</div>`;
    return;
  }
  if (state.saved.state === 'damaged') {
    out.innerHTML = `<div class="notice is-error">${icon('circle-alert')}<div><strong>The saved entry can't be read</strong><p>${escapeHtml(state.saved.error)}</p><p>Clear it, then save again or import a good .kcd file.</p></div></div>`;
    return;
  }

  const s = state.saved.snapshot;
  const meta = pairs => `<dl class="meta">${pairs.map(([k, v]) => `<div><dt class="label">${k}</dt><dd>${v}</dd></div>`).join('')}</dl>`;
  const table = (heads, rows) => `<div class="table-wrap"><table class="table"><thead><tr>${heads.map(h => `<th>${h}</th>`).join('')}</tr></thead><tbody>${rows.join('')}</tbody></table></div>`;
  const chips = values => `<div class="chips">${values.map(v => `<span>${escapeHtml(v)}</span>`).join('')}</div>`;
  const procRows = list => list.map(p => `<tr><td class="num">P${p.pid}</td><td>${escapeHtml(p.name)}</td><td class="num">${p.arrival}</td><td class="num">${p.burst}</td><td class="num">${p.priority}</td><td><span class="tag">${escapeHtml(p.status)}</span></td></tr>`);
  const procHeads = ['PID', 'Name', 'Arrival', 'Burst', 'Priority', 'Status'];
  const saved = ['Saved', escapeHtml(displayTime(s.savedAt))];

  let body = '';
  switch (s.module) {
    case 'process': body = meta([saved, ['Records', s.processes.length]]) + table(procHeads, procRows(s.processes)); break;
    case 'cpu': body = meta([saved, ['Algorithm', s.algorithm], ['Time quantum', s.quantum || '—']]) + table(procHeads, procRows(s.processes)); break;
    case 'memory':
      body = meta([saved, ['Algorithm', s.algorithm], ['Blocks', escapeHtml(s.blocks.join(', '))]])
        + table(['Process', 'Size', 'Block'], s.processes.map((size, i) => `<tr><td class="num">P${i + 1}</td><td class="num">${size}</td><td class="num">${!s.allocation.length ? '—' : s.allocation[i] ? `B${s.allocation[i]}` : '<span class="tag">Not allocated</span>'}</td></tr>`));
      break;
    case 'paging': body = meta([saved, ['Algorithm', s.algorithm], ['Frames', s.frames]]) + `<span class="label">Reference string</span>${chips(s.references)}`; break;
    case 'deadlock': body = meta([saved, ['Vertices', s.vertices], ['Edges', s.edges.length]]) + (s.edges.length ? table(['Edge', 'From', 'To'], s.edges.map(([a, b], i) => `<tr><td class="num">${i + 1}</td><td class="num">${a}</td><td class="num">${b}</td></tr>`)) : '<p class="muted">No edges.</p>'); break;
    case 'filesystem': body = meta([saved, ['Entries', s.nodes.length]]) + table(['Type', 'Name', 'Parent'], s.nodes.map(n => `<tr><td><span class="tag">${n.directory ? 'Dir' : 'File'}</span></td><td>${escapeHtml(n.name)}</td><td class="num">${escapeHtml(n.parent)}</td></tr>`)); break;
    case 'disk': body = meta([saved, ['Algorithm', s.algorithm], ['Head', s.head], ['Disk size', s.size], ['Direction', s.direction === 1 ? 'Right' : 'Left']]) + `<span class="label">Requests</span>${chips(s.requests)}`; break;
  }
  out.innerHTML = `<div class="saved-body">${body}</div>`;
}


/* ---------- Wiring ---------- */

Object.assign(ACTIONS, {
  'persist-save': el => persistSave(el.dataset.module),
  'persist-load': el => persistLoad(el.dataset.module),
  'persist-view': el => { viewedModule = el.dataset.module; renderPersistence(); $('savedViewCard').scrollIntoView({block: 'nearest'}); },
  'persist-clear': el => persistClear(el.dataset.module),
  'persist-save-all': persistSaveAll,
  'persist-load-all': persistLoadAll,
  'persist-clear-all': persistClearAll,
  'persist-export': persistExport,
  'persist-import': () => $('importFile').click(),
});

$('importFile').addEventListener('change', e => {
  const file = e.target.files[0];
  e.target.value = '';
  if (file) persistImport(file);
});
$('viewTabs').innerHTML = DATA_MODULES.map(m => {
  const on = m.key === viewedModule;
  return `<button class="tab" type="button" role="tab" aria-selected="${on}" tabindex="${on ? 0 : -1}" data-value="${m.key}">${m.title}</button>`;
}).join('');
initTabs('viewTabs', value => { viewedModule = value; renderPersistence(); });

// Never drop unsaved work silently: ask before the tab closes or reloads.
window.addEventListener('beforeunload', e => {
  if (DATA_MODULES.some(m => moduleState(m.key).unsaved)) { e.preventDefault(); e.returnValue = ''; }
});

PAGE_ENTER.persistence = renderPersistence;
if (hashPage() === 'persistence') renderPersistence();
