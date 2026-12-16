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
	mode = 4,
	portName = "";

const notes = [36, 38, 42, 46, 39, 45, 37, 56];

const palette = [
	{ id: 5, hex: "#ff3030" },
	{ id: 9, hex: "#ff8b30" },
	{ id: 13, hex: "#ffe030" },
	{ id: 21, hex: "#35e050" },
	{ id: 37, hex: "#30dfdf" },
	{ id: 45, hex: "#3070ff" },
	{ id: 53, hex: "#a050ff" },
	{ id: 57, hex: "#ff50b0" },
];

let colors = notes.map((_, i) => palette[i].id),
	steps = makeSteps();

function makeSteps() {
	return Array.from({ length: mode }, () => Array(64 / mode).fill(false));
}

function syncPattern() {
	engine.setPattern(mode, steps);
}

function emit() {
	if (win && !win.isDestroyed()) {
		win.webContents.send("state", {
			steps,
			current,
			running,
			bpm,
			mode,
			colors,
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

		let changed = false;

		if (Math.abs(nextBpm - bpm) > 0.001) {
			bpm = nextBpm;
			changed = true;
		}

		if (nextRunning !== running) {
			running = nextRunning;

			transportLed();

			changed = true;
		}

		if (nextCurrent !== current) {
			current = nextCurrent;

			cursor();

			changed = true;
		}

		if (changed) emit();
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

function stop() {
	if (engine.isPlaying()) {
		engine.setPlaying(false);
	}

	engine.silence();

	running = false;
	current = -1;

	cursor();
	transportLed();
	emit();
}

// APC Mini MIDI

function send(port, msg) {
	if (port) port.sendMessage(msg);
}

function silence() {
	engine.silence();
}

function pad(t, s) {
	return (7 - (t * (8 / mode) + Math.floor(s / 8))) * 8 + (s % 8);
}

function paint(t, s) {
	send(mo, [0x96, pad(t, s), steps[t][s] ? colors[t] : 0]);
}

function render() {
	steps.forEach((r, t) => r.forEach((_, s) => paint(t, s)));

	cursor();
	transportLed();
}

function cursor() {
	for (let i = 0; i < 8; i++) {
		send(mo, [0x90, 100 + i, current >= 0 && current % 8 === i ? 127 : 0]);
	}
}

function transportLed() {
	send(mo, [0x90, 0x70, running ? 1 : 0]);
}

function toggle(t, s) {
	if (!Number.isInteger(t) || !Number.isInteger(s) || !steps[t] || s < 0 || s >= steps[t].length) return;

	steps[t][s] = !steps[t][s];

	syncPattern();

	paint(t, s);
	emit();
}

function disconnectController() {
	if (mo) {
		send(mo, [0x90, 0x70, 0]);

		for (let n = 0; n < 64; n++) {
			send(mo, [0x96, n, 0]);
		}

		for (let i = 0; i < 8; i++) {
			send(mo, [0x90, 100 + i, 0]);
		}
	}

	for (const p of [mi, mo]) {
		if (p) p.closePort();
	}

	mi = mo = null;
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

			mi.on("message", (_, m) => {
				if (m[0] === 0x90 && m[2] > 0 && m[1] === 0x70) {
					play();

					return;
				}

				if (m[0] === 0x90 && m[2] > 0 && m[1] < 64) {
					const row = 7 - Math.floor(m[1] / 8),
						h = 8 / mode;

					toggle(Math.floor(row / h), (row % h) * 8 + (m[1] % 8));
				}
			});
		}

		if (cfg.output >= 0) {
			mo = new midi.Output();

			mo.openPort(cfg.output);
		}

		render();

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

			fs.writeFileSync(
				r.filePath,
				JSON.stringify(
					{
						version: 1,
						name,
						bpm,
						mode,
						colors,
						steps,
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

		const p = JSON.parse(fs.readFileSync(r.filePaths[0], "utf8"));

		if (
			![4, 8].includes(p.mode) ||
			!Number.isFinite(p.bpm) ||
			p.bpm < 30 ||
			p.bpm > 300 ||
			!Array.isArray(p.steps) ||
			p.steps.length !== p.mode ||
			!p.steps.every((r) => Array.isArray(r) && r.length === 64 / p.mode && r.every((v) => typeof v === "boolean")) ||
			!Array.isArray(p.colors) ||
			p.colors.length !== 8 ||
			!p.colors.every((c) => palette.some((x) => x.id === c))
		) {
			throw Error("Invalid pattern");
		}

		stop();

		mode = p.mode;
		steps = p.steps;
		colors = p.colors;

		syncPattern();

		setBpm(p.bpm);

		render();
		emit();

		return "Loaded: " + p.name;
	} catch (e) {
		logError(e);

		return e.message;
	}
});

ipcMain.handle("action", (_, a) => {
	switch (a.type) {
		case "pad":
			toggle(a.t, a.s);
			break;

		case "play":
			play();
			break;

		case "bpm":
			if (Number.isFinite(a.value)) {
				setBpm(a.value);
			}
			break;

		case "mode":
			if ([4, 8].includes(a.value) && mode !== a.value) {
				stop();

				mode = a.value;
				steps = makeSteps();

				syncPattern();

				render();
			}
			break;

		case "color":
			if (Number.isInteger(a.t) && a.t >= 0 && a.t < mode && palette.some((c) => c.id === a.value)) {
				colors[a.t] = a.value;

				steps[a.t].forEach((_, s) => paint(a.t, s));
			}
			break;

		case "clear":
			steps = makeSteps();

			syncPattern();

			render();
			silence();
			break;

		case "disconnect":
			disconnectController();
			break;
	}

	emit();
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
			width: 760,
			height: 800,
			minWidth: 480,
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
