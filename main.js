const { app, BrowserWindow, ipcMain, dialog } = require("electron");
const path = require("path"),
	fs = require("fs"),
	os = require("os");

const logPath = path.join(os.homedir(), "sequencer-debug.log");

fs.writeFileSync(logPath, "");

function log(message) {
	fs.appendFileSync(logPath, `[${new Date().toISOString()}] ${message}\n`);
}

function logError(error) {
	log(error?.stack || String(error));
}

process.on("uncaughtExceptionMonitor", logError);
process.on("unhandledRejection", logError);

log("Application started");
log(`Platform: ${process.platform}`);
log(`Architecture: ${process.arch}`);
log(`Electron: ${process.versions.electron}`);
log(`Node: ${process.versions.node}`);
log(`Packaged: ${app.isPackaged}`);
log(`Resources: ${process.resourcesPath}`);
log(`Directory: ${__dirname}`);

const enginePath = path.join(__dirname, "build", "Release", "engine.node");

log(`Engine path: ${enginePath}`);
log(`Engine exists: ${fs.existsSync(enginePath)}`);

log("Loading engine.node");

const engine = require(enginePath);

log("Native engine loaded");
log("Calling engine.hello");

console.log(engine.hello());

log("engine.hello completed");

let midi, midiError;

try {
	log("Loading @julusian/midi");

	midi = require("@julusian/midi");

	log("@julusian/midi loaded");
} catch (e) {
	midiError = e.message;

	logError(e);
}

let win,
	mi,
	mo,
	linkTimer,
	current = -1,
	running = false,
	bpm = 120,
	stepsPerBar = 16,
	portName = "";

const defaultNotes = [36, 38, 42, 46, 39, 45, 37, 56];

const palette = [
	{ id: 5, name: "Red", hex: "#ff0000" },
	{ id: 9, name: "Orange", hex: "#ff5400" },
	{ id: 13, name: "Yellow", hex: "#ffff00" },
	{ id: 21, name: "Green", hex: "#00ff00" },
	{ id: 37, name: "Sky blue", hex: "#00a9ff" },
	{ id: 45, name: "Blue", hex: "#0000ff" },
	{ id: 53, name: "Magenta", hex: "#ff00ff" },
	{ id: 57, name: "Pink", hex: "#ff0054" },
];

const gridSize = 8;
const patternColor = 49;
let nextTrackId = 1;
const defaultVelocity = 127;
const trackLengths = [...Array.from({ length: 16 }, (_, index) => index + 1), 32, 64];
let tracks = defaultNotes.slice(0, 4).map((_, i) => makeTrack(i, 0, 16));
let pages = [[]];
rebuildLayout();
let page = 0;
const controllerPreview = { colors: false, playhead: false };
const screenPreview = { colors: false, playhead: false };
const heldPads = new Map();
let selectedTrack = null;
let selectionTimer = null;

function makeTrack(index, pageIndex, length = 8) {
	return {
		id: nextTrackId++,
		page: pageIndex,
		pendingSlot: null,
		note: defaultNotes[index % defaultNotes.length],
		color: palette.filter(({ id }) => id !== 53)[index % (palette.length - 1)].id,
		steps: Array(length).fill(false),
		velocity: defaultVelocity,
		stepVelocities: Array(length).fill(null),
		variants: [],
		variantIndex: 0,
		muted: false,
	};
}

function rebuildLayout() {
	pages = pages.map(() => []);
	for (const [t, track] of tracks.entries()) {
		for (let offset = 0; offset < track.steps.length; offset += gridSize) {
			pages[track.page].push({ t, offset });
		}
	}
}

function rowsForSteps(steps) {
	return Math.ceil(steps / gridSize);
}

function fitsOnPage(pageIndex, extraRows) {
	return pages[pageIndex].length + extraRows <= gridSize;
}

function syncPattern() {
	engine.setPattern(stepsPerBar, tracks.map(({ id, note, steps, velocity, stepVelocities, muted }) => ({
		id,
		note,
		steps: steps.map((enabled, step) => enabled && !muted ? (stepVelocities[step] ?? velocity) : 0),
	})));
}

function saveActiveVariant(track) {
	if (track.variants.length) {
		track.variants[track.variantIndex] = { steps: track.steps, stepVelocities: track.stepVelocities };
	}
}

function takeApplied() {
	let changed = false;
	for (const { id, slot } of engine.takeAppliedPatterns()) {
		const track = tracks.find((item) => item.id === id);
		if (!track || !track.variants[slot]) continue;
		cancelHeldPads(track);
		track.variantIndex = slot;
		track.steps = track.variants[slot].steps;
		track.stepVelocities = track.variants[slot].stepVelocities;
		if (track.pendingSlot === slot) track.pendingSlot = null;
		changed = true;
	}
	return changed;
}

function queueTrack(track) {
	const variant = track.variants[track.pendingSlot];
	engine.queuePattern(track.id, track.pendingSlot,
		variant.steps.map((enabled, step) => enabled && !track.muted ? (variant.stepVelocities[step] ?? track.velocity) : 0));
}

function changeTracks() {
	takeApplied();
	for (const track of tracks) saveActiveVariant(track);
	syncPattern();
	for (const track of tracks) if (track.pendingSlot !== null) queueTrack(track);
	renderController();
	emit();
}

function selectPage(next) {
	if (!Number.isInteger(next) || next < 0 || next >= pages.length || next === page) return;
	clearSelection();
	page = next;
	renderController();
	emit();
}

function emit() {
	if (win && !win.isDestroyed()) {
		const held = velocityTarget();
		win.webContents.send("state", {
			tracks,
			selectedTrack: tracks.indexOf(selectedTrack),
			trackLengths,
			page,
			pageCount: pages.length,
			rows: pages[page],
			showColors: controllerPreview.colors || screenPreview.colors,
			screenNote: screenPreview.colors,
			showPlayhead: controllerPreview.playhead || screenPreview.playhead,
			stepVelocity: held && { t: tracks.indexOf(held.track), step: held.step, velocity: held.velocity },
			current: running ? current : -1,
			running,
			bpm,
			palette,
			portName,
			version: app.getVersion(),
		});
	}
}

// Native engine

function setBpm(value) {
	if (!Number.isFinite(value)) return;

	const nextBpm = Math.max(30, Math.min(300, value));

	engine.setBpm(nextBpm);

	bpm = nextBpm;

	emit();
}

function initLink() {
	log("initLink started");

	log("Calling engine.enableLink");

	engine.enableLink(true);

	log("engine.enableLink completed");
	log("Calling syncPattern");

	syncPattern();

	log("syncPattern completed");
	log("Calling engine.startEngine");

	engine.startEngine();

	log("engine.startEngine completed");
	log("Calling engine.getBpm");

	bpm = engine.getBpm();

	log(`engine.getBpm completed: ${bpm}`);

	let firstTick = true;

	linkTimer = setInterval(() => {
		if (firstTick) log("First engine tick: getBpm");

		const nextBpm = engine.getBpm();

		if (firstTick) log("First engine tick: isPlaying");

		const nextRunning = engine.isPlaying();

		if (firstTick) log("First engine tick: getCurrentStep");

		const nextCurrent = engine.getCurrentStep();

		if (firstTick) {
			log("First engine tick completed");
			firstTick = false;
		}

		let changed = takeApplied();

		if (Math.abs(nextBpm - bpm) > 0.001) {
			bpm = nextBpm;
			changed = true;
		}

		if (nextRunning !== running) {
			running = nextRunning;
			if (!running) {
				applyPendingWhenStopped();
				syncPattern();
			}

			changed = true;
		}

		if (nextCurrent !== current) {
			current = nextCurrent;

			changed = true;
		}

		if (changed) {
			renderController();
			emit();
		}
	}, 16);

	log("initLink completed");

	console.log("Native engine started");
}

function shutdownLink() {
	log("shutdownLink started");

	clearInterval(linkTimer);

	linkTimer = null;

	engine.shutdown();

	log("shutdownLink completed");
}

function play() {
	engine.setPlaying(!engine.isPlaying());
}

function applyPendingWhenStopped() {
	takeApplied();
	for (const track of tracks) {
		if (track.pendingSlot === null) continue;
		engine.cancelQueuedPattern(track.id);
		track.variantIndex = track.pendingSlot;
		track.pendingSlot = null;
		track.steps = track.variants[track.variantIndex].steps;
		track.stepVelocities = track.variants[track.variantIndex].stepVelocities;
	}
}

function stop() {
	applyPendingWhenStopped();
	syncPattern();
	if (engine.isPlaying()) {
		engine.setPlaying(false);
	}

	engine.silence();

	running = false;
	current = -1;

	renderController();
	emit();
}

// APC Mini MIDI

const velocityFader = 0x30;
const padHoldThresholdMs = 250;
const transportButton = 0x70;
const drumButton = 0x75;
const noteButton = 0x76;
const previousButton = 0x6a;
const nextButton = 0x6b;
const firstTrackButton = 0x64;
const upButton = 0x68;
const downButton = 0x69;
const muteButton = 0x72;
const ledValues = new Map();

function setLed(status, note, value) {
	const key = status * 128 + note;
	if (ledValues.get(key) === value) return;
	mo.sendMessage([status, note, value]);
	ledValues.set(key, value);
}

function renderController() {
	if (!mo?.isPortOpen()) return;
	const playingStep = running ? current : -1;
	const showColors = controllerPreview.colors || screenPreview.colors;
	const showPlayhead = controllerPreview.playhead || screenPreview.playhead;
	for (let row = 0; row < gridSize; row++) {
		const lane = pages[page][row];
		const track = lane && tracks[lane.t];
		for (let col = 0; col < gridSize; col++) {
			const step = (lane?.offset ?? 0) + col;
			let color = 0;
			let dim = Boolean(track?.muted);
			if (track && showColors) {
				if (lane.offset === 0) {
					if (col === (track.pendingSlot ?? track.variantIndex)) color = patternColor;
					else {
						color = track.color;
						dim = dim || !track.variants[col];
					}
				} else {
					color = track.color;
					dim = true;
				}
			} else if (track && step < track.steps.length) {
				const cursor = showPlayhead && playingStep >= 0 && playingStep % track.steps.length === step;
				if (cursor) color = 3;
				else if (selectedTrack === track || track.steps[step]) color = track.color;
			}
			const padNumber = (gridSize - 1 - row) * gridSize + col;
			const status = dim ? 0x92 : 0x96;
			// Update both brightness channels so the LED cache follows the actual pad.
			ledValues.delete((dim ? 0x96 : 0x92) * 128 + padNumber);
			setLed(status, padNumber, color);
		}
	}

	for (let col = 0; col < gridSize; col++) {
		setLed(0x90, firstTrackButton + col, Number(playingStep >= 0 && playingStep % gridSize === col));
	}
	setLed(0x90, transportButton, Number(running));
	setLed(0x90, drumButton, Number(showPlayhead));
	setLed(0x90, noteButton, Number(showColors));
}

function toggle(track, step) {
	track.steps[step] = !track.steps[step];
	if (!track.steps[step]) track.stepVelocities[step] = null;
	changeTracks();
}

function velocityTarget() {
	let target = null;
	for (const held of heldPads.values()) target = held;
	return target;
}

function setHeldVelocity(value) {
	const held = velocityTarget();
	if (!held || !isVelocity(value)) return;
	held.velocity = value;
	held.adjusted = true;
	emit();
}

function cancelHeldPads(track, firstStep = 0, endStep = track.steps.length) {
	for (const [pad, held] of heldPads) {
		if (held.track === track && held.step >= firstStep && held.step < endStep) heldPads.delete(pad);
	}
}

function controllerPad(note, pressed) {
	if (!pressed) {
		const held = heldPads.get(note);
		if (!held) return;
		heldPads.delete(note);
		const { track, step, velocity, adjusted, pressedAt } = held;
		if (!adjusted) {
			const wasHeld = performance.now() - pressedAt >= padHoldThresholdMs;
			if (wasHeld && track.steps[step]) emit();
			else toggle(track, step);
			return;
		}
		track.steps[step] = true;
		track.stepVelocities[step] = velocity === track.velocity ? null : velocity;
		changeTracks();
		return;
	}
	if (heldPads.has(note)) return;

	const row = gridSize - 1 - Math.floor(note / gridSize);
	const lane = pages[page][row];
	if (!lane) return;
	const track = tracks[lane.t];
	if (controllerPreview.colors || screenPreview.colors) {
		if (lane.offset === 0) selectPattern(track, note % gridSize);
		return;
	}
	const step = lane.offset + note % gridSize;
	if (step >= track.steps.length) return;
	heldPads.set(note, {
		track,
		step,
		velocity: track.stepVelocities[step] ?? track.velocity,
		adjusted: false,
		pressedAt: performance.now(),
	});
	emit();
}

function setPreview(source, mode, pressed) {
	if (source[mode] === pressed) return;
	if (mode === "colors" && pressed) heldPads.clear();
	source[mode] = pressed;
	renderController();
	emit();
}

function clearSelection() {
	clearTimeout(selectionTimer);
	selectedTrack = null;
}

function refreshSelection() {
	clearTimeout(selectionTimer);
	selectionTimer = setTimeout(() => {
		clearSelection();
		renderController();
		emit();
	}, 5000);
}

function selectTrack(direction) {
	const visible = pages[page].filter(({ offset }) => offset === 0).map(({ t }) => tracks[t]);
	const index = visible.indexOf(selectedTrack);
	const next = index < 0 ? (direction > 0 ? 0 : visible.length - 1) : index + direction;
	selectedTrack = visible[next] ?? null;
	if (selectedTrack) refreshSelection();
	else clearSelection();
	renderController();
	emit();
}

function selectPattern(track, slot) {
	if (!track || !Number.isInteger(slot) || slot < 0 || slot >= gridSize) return;
	takeApplied();
	cancelHeldPads(track);
	if (!track.variants.length) {
		track.variants[0] = { steps: track.steps, stepVelocities: track.stepVelocities };
	}
	saveActiveVariant(track);
	if (slot === track.variantIndex) {
		engine.cancelQueuedPattern(track.id);
		takeApplied();
		if (slot !== track.variantIndex) {
			selectPattern(track, slot);
			return;
		}
		track.pendingSlot = null;
		renderController();
		emit();
		return;
	}
	if (!track.variants[slot]) {
		track.variants[slot] = { steps: [...track.steps], stepVelocities: [...track.stepVelocities] };
	}
	if (!engine.isPlaying()) {
		engine.cancelQueuedPattern(track.id);
		track.pendingSlot = null;
		track.variantIndex = slot;
		track.steps = track.variants[slot].steps;
		track.stepVelocities = track.variants[slot].stepVelocities;
		changeTracks();
		return;
	}
	track.pendingSlot = slot;
	queueTrack(track);
	renderController();
	emit();
}

function toggleMute() {
	if (!selectedTrack) return;
	selectedTrack.muted = !selectedTrack.muted;
	refreshSelection();
	changeTracks();
}

function navigateHorizontal(direction) {
	selectPage(page + direction);
}

function controllerMessage(_, [status, note, velocity]) {
	if (status === 0xb0 && note === velocityFader) {
		setHeldVelocity(Math.max(1, velocity));
		return;
	}
	if (status !== 0x90 && status !== 0x80) return;
	const pressed = status === 0x90 && velocity > 0;
	if (note >= 0 && note < gridSize * gridSize) {
		controllerPad(note, pressed);
		return;
	}

	if (note === drumButton || note === noteButton) {
		setPreview(controllerPreview, note === drumButton ? "playhead" : "colors", pressed);
		return;
	}
	if (!pressed) return;

	if (note === transportButton) play();
	else if (note === upButton || note === downButton) selectTrack(note === downButton ? 1 : -1);
	else if (note === muteButton) toggleMute();
	else if (note === previousButton || note === nextButton) {
		navigateHorizontal(note === nextButton ? 1 : -1);
	}
}

function disconnectController() {
	if (mo?.isPortOpen()) {
		for (const key of ledValues.keys()) {
			setLed(Math.floor(key / 128), key % 128, 0);
		}
	}

	for (const port of [mi, mo]) {
		if (port?.isPortOpen()) port.closePort();
	}

	mi = mo = null;
	ledValues.clear();
	heldPads.clear();
	clearSelection();
	controllerPreview.colors = controllerPreview.playhead = false;
	emit();
}

function deletePort() {
	stop();

	engine.closeMidiPort();

	portName = "";

	emit();
}

function ports(p) {
	return Array.from({ length: p.getPortCount() }, (_, i) => p.getPortName(i));
}

ipcMain.handle("ports", () =>
	midi
		? {
				inputs: ports(new midi.Input()),
				outputs: ports(new midi.Output()),
			}
		: {
				inputs: [],
				outputs: [],
				error: midiError,
			},
);

ipcMain.handle("connect", (_, cfg) => {
	try {
		log("Connecting MIDI controller");

		disconnectController();

		if (!midi) throw Error(midiError);

		if (cfg.input >= 0) {
			mi = new midi.Input();

			mi.openPort(cfg.input);

			mi.on("message", controllerMessage);
		}

		if (cfg.output >= 0) {
			mo = new midi.Output();

			mo.openPort(cfg.output);
		}

		renderController();

		log("MIDI controller connected");

		return "Controller connected";
	} catch (e) {
		logError(e);

		disconnectController();

		return e.message;
	}
});

ipcMain.handle("virtual-port", (_, cfg) => {
	try {
		if (cfg.type === "delete") {
			deletePort();

			return "Port deleted";
		}

		const name = String(cfg.name || "").trim();

		if (!name || name.length > 30) {
			throw Error("Enter a port name (1–30 characters)");
		}

		if (portName) {
			throw Error("Delete the current port first");
		}

		if (engine.isPlaying()) stop();

		log(`Opening MIDI port: ${name}`);

		engine.openMidiPort(name, cfg.type === "existing");

		log("MIDI port opened");

		portName = name;

		emit();

		return "MIDI output: " + name;
	} catch (e) {
		logError(e);

		return e.message;
	}
});

function isStepArray(steps, lengths) {
	return Array.isArray(steps) && lengths.includes(steps.length) && steps.every((v) => typeof v === "boolean");
}

function isNote(note) {
	return Number.isInteger(note) && note >= 0 && note <= 127;
}

function isColor(color) {
	return palette.some(({ id }) => id === color);
}

function isVelocity(velocity) {
	return Number.isInteger(velocity) && velocity >= 1 && velocity <= defaultVelocity;
}

function isTrack(track) {
	return track && isNote(track.note) && isColor(track.color) && isStepArray(track.steps, trackLengths);
}

function hasTrackVelocities(track) {
	return isVelocity(track.velocity) &&
		Array.isArray(track.stepVelocities) && track.stepVelocities.length === track.steps.length &&
		track.stepVelocities.every((value, step) => value === null || (track.steps[step] && isVelocity(value)));
}

function hasVariants(track) {
	return typeof track.muted === "boolean" && Array.isArray(track.variants) && track.variants.length > 0 &&
		Number.isInteger(track.variantIndex) && track.variantIndex >= 0 && track.variantIndex < track.variants.length &&
		track.variants.every((variant) => variant === null || (isStepArray(variant.steps, [track.steps.length]) &&
			hasTrackVelocities({ ...variant, velocity: track.velocity }))) && Boolean(track.variants[track.variantIndex]);
}

function readPattern(pattern) {
	if (!Number.isFinite(pattern?.bpm) || pattern.bpm < 30 || pattern.bpm > 300) {
		throw Error("Invalid pattern");
	}

	if ([8, 16].includes(pattern.stepsPerBar)) {
		if ([3, 4, 5].includes(pattern.version) && Array.isArray(pattern.pages) && pattern.pages.length &&
			pattern.pages.every((group) => Array.isArray(group) &&
				group.every((track) => isTrack(track) && (pattern.version === 3 || hasTrackVelocities(track)) &&
					(pattern.version !== 5 || hasVariants(track))) &&
				group.reduce((total, track) => total + rowsForSteps(track.steps.length), 0) <= gridSize)) {
			return pattern;
		}
		if (pattern.version === 2 && Array.isArray(pattern.tracks) && pattern.tracks.every(isTrack)) {
			let group = [];
			let occupied = 0;
			const savedPages = [group];
			for (const track of pattern.tracks) {
				const trackRows = rowsForSteps(track.steps.length);
				if (occupied + trackRows > gridSize) {
					group = [];
					occupied = 0;
					savedPages.push(group);
				}
				group.push(track);
				occupied += trackRows;
			}
			return { ...pattern, pages: savedPages };
		}
	}

	const { mode, steps, colors } = pattern;
	if ((pattern.version === 1 || pattern.version === undefined) && [4, 8].includes(mode) &&
		Array.isArray(steps) && steps.length === mode && steps.every((row) => isStepArray(row, [64 / mode])) &&
		Array.isArray(colors) && colors.length === gridSize && colors.every(isColor)) {
		return {
			...pattern,
			stepsPerBar: 64 / mode,
			pages: [steps.map((row, i) => ({ note: defaultNotes[i], color: colors[i], steps: row }))],
		};
	}
	throw Error("Invalid pattern");
}

ipcMain.handle("pattern", async (_, a) => {
	try {
		if (a.type === "save") {
			const name = String(a.name || "").trim();

			if (!name) {
				throw Error("Enter a pattern name");
			}

			const r = await dialog.showSaveDialog(win, {
				defaultPath: name.replace(/[\\/:*?"<>|]/g, "_") + ".json",
				filters: [
					{
						name: "Sequencer pattern",
						extensions: ["json"],
					},
				],
			});

			if (r.canceled) return "Cancelled";

			takeApplied();
			fs.writeFileSync(
				r.filePath,
				JSON.stringify(
					{
						version: 5,
						name,
						bpm,
						stepsPerBar,
						pages: pages.map((rows) => rows.filter(({ offset }) => offset === 0).map(({ t }) => {
							const { note, color, steps, velocity, stepVelocities, variants, variantIndex, muted } = tracks[t];
							return { note, color, steps, velocity, stepVelocities,
								variants: variants.length ? variants : [{ steps, stepVelocities }], variantIndex, muted };
						})),
					},
					null,
					2,
				),
			);

			return "Saved: " + name;
		}

		const r = await dialog.showOpenDialog(win, {
			properties: ["openFile"],
			filters: [
				{
					name: "Sequencer pattern",
					extensions: ["json"],
				},
			],
		});

		if (r.canceled) return "Cancelled";

		const p = readPattern(JSON.parse(fs.readFileSync(r.filePaths[0], "utf8")));
		if (p.version === 5 && p.pages.some((group) => group.some((track) => track.variants.length > 8))) {
			throw Error("Pattern contains more than 8 variations on a track");
		}

		stop();
		heldPads.clear();
		clearSelection();
		tracks = p.pages.flatMap((group, pageIndex) => group.map((saved) => {
			const velocity = p.version >= 4 ? saved.velocity : defaultVelocity;
			const steps = saved.steps;
			const stepVelocities = p.version >= 4 ? saved.stepVelocities : Array(steps.length).fill(null);
			const variants = p.version === 5 ? saved.variants : [];
			const variantIndex = p.version === 5 ? saved.variantIndex : 0;
			const active = variants.length ? variants[variantIndex] : { steps, stepVelocities };
			return { id: nextTrackId++, pendingSlot: null, note: saved.note, color: saved.color, page: pageIndex, velocity, variants,
				variantIndex, muted: p.version === 5 ? saved.muted : false, ...active };
		}));
		pages = p.pages.map(() => []);
		stepsPerBar = p.stepsPerBar;
		page = 0;
		rebuildLayout();
		changeTracks();
		setBpm(p.bpm);

		return "Loaded: " + p.name;
	} catch (e) {
		logError(e);

		return e.message;
	}
});

ipcMain.handle("action", (_, a) => {
	const track = Number.isInteger(a.t) ? tracks[a.t] : undefined;

	switch (a.type) {
		case "pad":
			if (track && track.page === page && a.page === page &&
				Number.isInteger(a.s) && a.s >= 0 && a.s < track.steps.length) {
				cancelHeldPads(track, a.s, a.s + 1);
				toggle(track, a.s);
			}
			break;
		case "page":
			selectPage(a.value);
			break;
		case "select-track":
			if (a.direction === 1 || a.direction === -1) selectTrack(a.direction);
			break;
		case "mute-track":
			toggleMute();
			break;
		case "navigate":
			if (a.direction === 1 || a.direction === -1) navigateHorizontal(a.direction);
			break;
		case "select-pattern":
			if (track && track.page === page && a.page === page &&
				(controllerPreview.colors || screenPreview.colors)) selectPattern(track, a.slot);
			break;
		case "preview":
			if ((a.mode === "colors" || a.mode === "playhead") && typeof a.pressed === "boolean") {
				setPreview(screenPreview, a.mode, a.pressed);
			}
			break;
		case "play":
			play();
			break;
		case "bpm":
			setBpm(a.value);
			break;
		case "add-page":
			pages.push([]);
			selectPage(pages.length - 1);
			break;
		case "add-track": {
			if (a.page !== page || !fitsOnPage(page, 1)) break;
			const nextPageTrack = tracks.findIndex((entry) => entry.page > page);
			const position = nextPageTrack === -1 ? tracks.length : nextPageTrack;
			tracks.splice(position, 0, makeTrack(tracks.length, page));
			rebuildLayout();
			changeTracks();
			break;
		}
		case "remove-track":
			if (!track || track.page !== page) break;
			cancelHeldPads(track);
			if (selectedTrack === track) clearSelection();
			tracks.splice(a.t, 1);
			rebuildLayout();
			changeTracks();
			break;
		case "track-length":
			if (!track || track.page !== page || !trackLengths.includes(a.value) ||
				!fitsOnPage(track.page, rowsForSteps(a.value) - rowsForSteps(track.steps.length))) {
				emit();
				break;
			}
			if (track.steps.length === a.value) break;
			cancelHeldPads(track);
			for (const variant of track.variants) {
				if (!variant) continue;
				variant.steps = Array.from({ length: a.value }, (_, step) => variant.steps[step] ?? false);
				variant.stepVelocities = Array.from({ length: a.value }, (_, step) => variant.stepVelocities[step] ?? null);
			}
			if (track.variants.length) {
				track.steps = track.variants[track.variantIndex].steps;
				track.stepVelocities = track.variants[track.variantIndex].stepVelocities;
			}
			track.steps = Array.from({ length: a.value }, (_, step) => track.steps[step] ?? false);
			track.stepVelocities = Array.from({ length: a.value }, (_, step) => track.stepVelocities[step] ?? null);
			rebuildLayout();
			changeTracks();
			break;
		case "track-velocity":
			if (!track || track.page !== page || !isVelocity(a.value) || track.velocity === a.value) break;
			cancelHeldPads(track);
			track.velocity = a.value;
			track.stepVelocities.fill(null);
			for (const variant of track.variants) if (variant) variant.stepVelocities.fill(null);
			changeTracks();
			break;
		case "held-velocity": {
			const held = velocityTarget();
			if (held && tracks[a.t] === held.track && a.s === held.step) setHeldVelocity(a.value);
			break;
		}
		case "track-note":
			if (!track || !isNote(a.value)) break;
			track.note = a.value;
			changeTracks();
			break;
		case "color":
			if (!track || !isColor(a.value) || a.value === 53) break;
			track.color = a.value;
			renderController();
			emit();
			break;
		case "clear":
			heldPads.clear();
			for (const track of tracks) {
				track.steps.fill(false);
				track.stepVelocities.fill(null);
				for (const variant of track.variants) {
					if (!variant) continue;
					variant.steps.fill(false);
					variant.stepVelocities.fill(null);
				}
			}
			changeTracks();
			engine.silence();
			break;
		case "disconnect":
			disconnectController();
			break;
	}
});

app.on("child-process-gone", (_, details) => {
	log(`Child process gone: ${JSON.stringify(details)}`);
});

log("Waiting for Electron ready");

app
	.whenReady()
	.then(async () => {
		log("Electron ready");

		initLink();

		log("Creating BrowserWindow");

		win = new BrowserWindow({
			width: 900,
			height: 800,
			minWidth: 620,
			minHeight: 560,
			webPreferences: {
				preload: path.join(__dirname, "preload.js"),
				contextIsolation: true,
				nodeIntegration: false,
			},
		});

		log("BrowserWindow created");

		win.on("show", () => {
			log("BrowserWindow shown");
		});

		win.on("unresponsive", () => {
			log("BrowserWindow unresponsive");
		});

		win.on("closed", () => {
			log("BrowserWindow closed");
		});

		win.webContents.on("did-finish-load", () => {
			log("Renderer loaded");

			emit();
		});

		win.webContents.on("did-fail-load", (_, code, description) => {
			log(`Renderer failed: ${code} ${description}`);
		});

		win.webContents.on("render-process-gone", (_, details) => {
			log(`Renderer process gone: ${JSON.stringify(details)}`);
		});

		win.webContents.on("preload-error", (_, preloadPath, error) => {
			log(`Preload error: ${preloadPath}`);

			logError(error);
		});

		const indexPath = path.join(__dirname, "index.html");

		log(`Loading HTML: ${indexPath}`);
		log(`HTML exists: ${fs.existsSync(indexPath)}`);

		await win.loadFile(indexPath);

		log("Application startup completed");
	})
	.catch((error) => {
		logError(error);

		dialog.showErrorBox("Sequencer startup error", `${error.message}\n\nDebug log: ${logPath}`);

		app.exit(1);
	});

app.on("window-all-closed", () => {
	log("All windows closed");

	shutdownLink();
	disconnectController();

	app.quit();
});
