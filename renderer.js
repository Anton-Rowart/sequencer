const $ = (id) => document.getElementById(id),
	action = (type, extra = {}) => window.api.action({ type, ...extra });
const gridSize = 8;
const noteNames = ["C", "C♯", "D", "D♯", "E", "F", "F♯", "G", "G♯", "A", "A♯", "B"];
let state;
let tabButtons = [];
let velocityTrack = null;

function button(text, label) {
	const element = document.createElement("button");
	element.textContent = text;
	if (label) element.setAttribute("aria-label", label);
	return element;
}

function select(label, options) {
	const element = document.createElement("select");
	element.setAttribute("aria-label", label);
	element.append(...options);
	return element;
}

function chooseColor(t) {
	$("swatches").replaceChildren(...state.palette.filter(({ id }) => id !== 53).map(({ name, id, hex }) => {
		const swatch = button("", name);
		swatch.title = name;
		swatch.style.background = hex;
		swatch.setAttribute("aria-pressed", String(state.tracks[t].color === id));
		swatch.onclick = () => {
			action("color", { t, value: id });
			$("colorDialog").close();
		};
		return swatch;
	}));
	$("colorDialog").showModal();
}

function editTrackVelocity(t) {
	velocityTrack = t;
	$("trackVelocityTitle").textContent = `Track ${t + 1} velocity`;
	$("trackVelocityValue").value = state.tracks[t].velocity;
	$("trackVelocityDialog").showModal();
	$("trackVelocityValue").select();
}

$("trackVelocityForm").onsubmit = (event) => {
	event.preventDefault();
	action("track-velocity", { t: velocityTrack, value: $("trackVelocityValue").valueAsNumber });
	$("trackVelocityDialog").close();
};
$("trackVelocityCancel").onclick = () => $("trackVelocityDialog").close();

function renderHeldVelocity() {
	const held = state.stepVelocity;
	$("stepVelocityPopup").hidden = !held;
	if (!held) return;
	$("stepVelocityTitle").textContent = `Track ${held.t + 1} · Step ${held.step + 1}`;
	$("stepVelocityValue").value = held.velocity;
	$("stepVelocityNumber").value = held.velocity;
}

$("stepVelocityValue").oninput = () => {
	const held = state.stepVelocity;
	if (held) action("held-velocity", { t: held.t, s: held.step, value: $("stepVelocityValue").valueAsNumber });
};

function buildRow(index) {
	const row = document.createElement("div");
	row.className = "track empty";
	const controls = document.createElement("div");
	controls.className = "track-controls";
	const title = document.createElement("span");
	title.className = "track-number";
	const color = button("");
	color.className = "track-color";
	color.onclick = () => chooseColor(state.rows[index].t);
	const length = select("", []);
	length.onchange = () => {
		const { t } = state.rows[index];
		const track = state.tracks[t];
		const value = Number(length.value);
		const patterns = track.variants.length ? track.variants : [track];
		if (patterns.some((pattern) => pattern && pattern.steps.slice(value).some(Boolean)) &&
			!confirm("Shorten this track and discard steps beyond its new length in all variations?")) {
			length.value = track.steps.length;
			return;
		}
		action("track-length", { t, value });
	};
	const note = select("", Array.from({ length: 128 }, (_, n) =>
		new Option(`${noteNames[n % 12]}${Math.floor(n / 12) - 1} · ${n}`, n),
	));
	note.onchange = () => action("track-note", { t: state.rows[index].t, value: Number(note.value) });
	const velocity = button("");
	velocity.onclick = () => editTrackVelocity(state.rows[index].t);
	const remove = button("×");
	remove.className = "remove-track";
	remove.onclick = () => {
		const { t } = state.rows[index];
		const track = state.tracks[t];
		const patterns = track.variants.length ? track.variants : [track];
		if (!patterns.some((pattern) => pattern && pattern.steps.some(Boolean)) || confirm(`Remove track ${t + 1} and all its variations?`)) {
			action("remove-track", { t });
		}
	};
	controls.append(title, color, length, note, velocity, remove);
	const range = document.createElement("span");
	range.className = "step-range";
	const sidebar = document.createElement("div");
	sidebar.className = "track-sidebar";
	sidebar.append(controls, range);
	const pads = Array.from({ length: gridSize }, (_, col) => {
		const pad = button("");
		pad.className = "pad";
		pad.disabled = true;
		pad.onclick = () => {
			const { t, offset } = state.rows[index];
			if (state.showColors) {
				if (offset === 0) action("select-pattern", { t, slot: col, page: state.page });
			} else {
				action("pad", { t, s: offset + col, page: state.page });
			}
		};
		return pad;
	});
	row.append(sidebar, ...pads);
	$("grid").append(row);
	return { row, title, color, length, note, velocity, remove, range, pads };
}

const rows = Array.from({ length: gridSize }, (_, i) => buildRow(i));
const leds = Array.from({ length: gridSize }, () => {
	const led = document.createElement("div");
	led.className = "led";
	$("leds").append(led);
	return led;
});

function renderPages() {
	if (tabButtons.length !== state.pageCount) {
		tabButtons = Array.from({ length: state.pageCount }, (_, page) => {
			const tab = button(String(page + 1), `Page ${page + 1}`);
			tab.onclick = () => action("page", { value: page });
			return tab;
		});
		$("pages").replaceChildren(...tabButtons);
	}
	for (const [page, tab] of tabButtons.entries()) {
		tab.setAttribute("aria-current", page === state.page ? "page" : "false");
	}
	const activeTab = tabButtons[state.page];
	const pages = $("pages");
	if (activeTab.offsetLeft < pages.scrollLeft) pages.scrollLeft = activeTab.offsetLeft;
	const tabEnd = activeTab.offsetLeft + activeTab.offsetWidth;
	if (tabEnd > pages.scrollLeft + pages.clientWidth) pages.scrollLeft = tabEnd - pages.clientWidth;
	updateNavigation();
}

function updateNavigation() {
	const selected = state.selectedTrack >= 0 ? state.tracks[state.selectedTrack] : null;
	$("prevPage").disabled = state.page === 0;
	$("nextPage").disabled = state.page >= state.pageCount - 1;
	$("prevPage").title = "Previous page";
	$("nextPage").title = "Next page";
	$("prevPage").setAttribute("aria-label", $("prevPage").title);
	$("nextPage").setAttribute("aria-label", $("nextPage").title);
	$("muteTrack").disabled = !selected;
	$("muteTrack").setAttribute("aria-pressed", String(Boolean(selected?.muted)));
	$("upTrack").disabled = $("downTrack").disabled = state.rows.length === 0;
}

function disablePad(pad) {
	pad.disabled = true;
	pad.classList.remove("on", "preview", "cursor", "pattern-active", "pattern-saved", "pattern-free", "pattern-pending", "pattern-continuation");
	pad.textContent = "";
	pad.removeAttribute("title");
	pad.removeAttribute("aria-label");
	pad.removeAttribute("aria-pressed");
}

function renderTracks() {
	const freeRows = gridSize - state.rows.length;
	$("addTrack").disabled = freeRows === 0;
	for (const [index, { row, title, color, length, note, velocity, remove, range, pads }] of rows.entries()) {
		const lane = state.rows[index];
		row.classList.toggle("empty", !lane);
		if (!lane) row.classList.remove("selected", "muted");
		row.classList.toggle("continuation", Boolean(lane?.offset));
		if (!lane) {
			pads.forEach(disablePad);
			continue;
		}

		const { t, offset } = lane;
		const track = state.tracks[t];
		const swatch = state.palette.find(({ id }) => id === track.color);
		const trackLabel = `Track ${t + 1}`;
		row.classList.toggle("selected", state.selectedTrack === t);
		row.classList.toggle("muted", track.muted);
		row.style.setProperty("--track-color", swatch.hex);
		if (offset === 0) {
			title.textContent = track.variants.length > 1 ? `${t + 1}·${track.variantIndex + 1}` : String(t + 1);
			title.title = track.variants.length > 1
				? `Track ${t + 1}, variation ${track.variantIndex + 1} of ${track.variants.length}`
				: track.muted ? "Muted" : trackLabel;
			color.title = swatch.name;
			color.setAttribute("aria-label", `${trackLabel} color`);
			length.setAttribute("aria-label", `${trackLabel} length`);
			note.setAttribute("aria-label", `${trackLabel} MIDI note`);
			remove.setAttribute("aria-label", `Remove ${trackLabel.toLowerCase()}`);
			const availableRows = Math.ceil(track.steps.length / gridSize) + freeRows;
			for (const option of length.options) {
				option.disabled = Number(option.value) > availableRows * gridSize;
			}
			length.value = track.steps.length;
			note.value = track.note;
			velocity.textContent = `Vel ${track.velocity}`;
			velocity.setAttribute("aria-label", `${trackLabel} velocity, ${track.velocity}`);
		} else {
			const end = Math.min(offset + gridSize, track.steps.length);
			range.textContent = end === offset + 1 ? String(end) : `${offset + 1}–${end}`;
		}
		for (const [col, pad] of pads.entries()) {
			const step = offset + col;
			if (state.showColors) {
				pad.disabled = offset !== 0;
				pad.classList.remove("on", "preview", "cursor");
				pad.classList.toggle("pattern-continuation", offset !== 0);
				pad.classList.toggle("pattern-active", offset === 0 && col === (track.pendingSlot ?? track.variantIndex));
				pad.classList.toggle("pattern-saved", offset === 0 && col !== (track.pendingSlot ?? track.variantIndex) && Boolean(track.variants[col]));
				pad.classList.toggle("pattern-free", offset === 0 && col !== (track.pendingSlot ?? track.variantIndex) && !track.variants[col]);
				pad.classList.toggle("pattern-pending", offset === 0 && col === track.pendingSlot);
				pad.textContent = offset === 0 ? String(col + 1) : "";
				pad.setAttribute("aria-label", `${trackLabel}, pattern ${col + 1}${col === track.variantIndex ? ", playing" : col === track.pendingSlot ? ", queued" : track.variants[col] ? ", saved" : ", empty"}`);
				pad.setAttribute("aria-pressed", String(col === track.variantIndex));
				pad.title = pad.getAttribute("aria-label");
				continue;
			}
			pad.classList.remove("pattern-active", "pattern-saved", "pattern-free", "pattern-pending", "pattern-continuation");
			if (step >= track.steps.length) {
				disablePad(pad);
				continue;
			}
			pad.disabled = false;
			const customVelocity = track.stepVelocities[step];
			const label = `${trackLabel}, step ${step + 1}`;
			const description = track.steps[step]
				? `${label}, ${customVelocity === null ? "velocity" : "custom velocity"} ${customVelocity ?? track.velocity}`
				: label;
			pad.textContent = customVelocity ?? "";
			pad.setAttribute("aria-label", description);
			pad.title = description;
			pad.setAttribute("aria-pressed", String(track.steps[step]));
			pad.classList.toggle("on", track.steps[step]);
			pad.classList.toggle("preview", state.selectedTrack === t);
			pad.classList.toggle("cursor", state.showPlayhead &&
				state.current >= 0 && state.current % track.steps.length === step);
		}
	}
	leds.forEach((led, col) => led.classList.toggle("on", state.current >= 0 && state.current % gridSize === col));
	updateNavigation();
	$("notePreview").setAttribute("aria-pressed", String(state.showColors));
	$("drumPreview").setAttribute("aria-pressed", String(state.showPlayhead));
}

function bindPreview(id, mode) {
	const control = $(id);
	const setPressed = (pressed) => action("preview", { mode, pressed });
	control.onpointerdown = (event) => {
		if (event.button !== 0) return;
		control.setPointerCapture(event.pointerId);
		setPressed(true);
	};
	control.onpointerup = control.onpointercancel = control.onlostpointercapture = () => setPressed(false);
	control.onkeydown = (event) => {
		if (event.key !== " " && event.key !== "Enter") return;
		event.preventDefault();
		if (!event.repeat) setPressed(true);
	};
	control.onkeyup = (event) => {
		if (event.key === " " || event.key === "Enter") setPressed(false);
	};
	control.onblur = () => setPressed(false);
	window.addEventListener("blur", () => setPressed(false));
}

$("notePreview").onclick = () => action("preview", { mode: "colors", pressed: !state.screenNote });
bindPreview("drumPreview", "playhead");

$("addPage").onclick = () => action("add-page");
$("addTrack").onclick = () => action("add-track", { page: state.page });
$("upTrack").onclick = () => action("select-track", { direction: -1 });
$("downTrack").onclick = () => action("select-track", { direction: 1 });
$("muteTrack").onclick = () => action("mute-track");
$("prevPage").onclick = () => action("navigate", { direction: -1 });
$("nextPage").onclick = () => action("navigate", { direction: 1 });
$("colorClose").onclick = () => $("colorDialog").close();

let bpm = 120,
	drag = null;
const shapes = [
	"5,2 25,2 29,5 25,8 5,8 1,5",
	"26,9 30,6 33,10 33,20 29,23 26,19",
	"26,28 29,25 33,29 33,39 30,43 26,39",
	"5,40 25,40 29,44 25,47 5,47 1,44",
	"0,29 4,25 7,28 7,39 3,43 0,39",
	"0,10 3,6 7,9 7,19 4,23 0,20",
	"5,21 25,21 29,24 25,27 5,27 1,24",
];
const masks = ["abcdef", "bc", "abdeg", "abcdg", "bcfg", "acdfg", "acdefg", "abc", "abcdefg", "abcdfg"];
function draw() {
	$("digits").innerHTML = String(bpm)
		.padStart(3, " ")
		.split("")
		.map(
			(n, i) =>
				`<g transform="translate(${i * 35},0) scale(.95,1)">${shapes.map((p, j) => `<polygon points="${p}" fill="${(masks[n] || "").includes("abcdefg"[j]) ? "#ff4545" : "#411919"}"/>`).join("")}</g>`,
		)
		.join("");
}
function setBpm(v) {
	bpm = Math.max(30, Math.min(300, Math.round(Number(v) || 120)));
	draw();
	action("bpm", { value: bpm });
}
function edit() {
	const input = $("bpm");
	input.hidden = false;
	input.value = bpm;
	input.focus();
	input.select();
}
$("tempo").addEventListener("pointerdown", (e) => {
	if (e.target === $("bpm") || e.button !== 0) return;
	drag = { y: e.clientY, start: bpm, moved: false };
	$("tempo").setPointerCapture(e.pointerId);
});
$("tempo").addEventListener("pointermove", (e) => {
	if (!drag) return;
	const delta = drag.y - e.clientY;
	if (Math.abs(delta) > 3) drag.moved = true;
	if (drag.moved) setBpm(drag.start + Math.round(delta / 2));
});
$("tempo").addEventListener("pointerup", () => {
	if (!drag) return;
	const moved = drag.moved;
	drag = null;
	if (!moved) edit();
});
$("tempo").addEventListener("pointercancel", () => {
	drag = null;
});
$("tempo").addEventListener("keydown", (e) => {
	if (e.target === $("bpm")) return;
	if (e.key === "Enter" || e.key === " ") {
		e.preventDefault();
		edit();
	}
	if (e.key === "ArrowUp" || e.key === "ArrowDown") {
		e.preventDefault();
		setBpm(bpm + (e.key === "ArrowUp" ? 1 : -1));
	}
});
$("bpm").addEventListener("blur", () => {
	if (!$("bpm").hidden) {
		setBpm($("bpm").value);
		$("bpm").hidden = true;
	}
});
$("bpm").addEventListener("keydown", (e) => {
	if (e.key === "Enter") $("bpm").blur();
	if (e.key === "Escape") {
		$("bpm").value = bpm;
		$("bpm").blur();
	}
});
draw();
window.api.state((next) => {
	const tempo = Math.round(next.bpm);
	if (!drag && $("bpm").hidden && bpm !== tempo) {
		bpm = tempo;
		draw();
	}
	if (!state) {
		for (const { length } of rows) {
			length.append(...next.trackLengths.map((n) => new Option(`${n} ${n === 1 ? "step" : "steps"}`, n)));
		}
	}
	const pageChanged = state?.page !== next.page || state?.pageCount !== next.pageCount;
	state = next;
	if (pageChanged) renderPages();
	renderTracks();
	renderHeldVelocity();
	const playLabel = state.running ? "Stop" : "Play";
	$("play").textContent = state.running ? "■" : "▶";
	$("play").setAttribute("aria-label", playLabel);
	$("play").title = playLabel;
	$("version").textContent = `v${state.version}`;
});
$("save").onclick = () => {
	$("patternName").value = "";
	$("saveDialog").showModal();
	$("patternName").focus();
};
$("saveCancel").onclick = () => $("saveDialog").close();
$("saveConfirm").onclick = async () => {
	const name = $("patternName").value.trim();
	if (!name) return;
	$("saveDialog").close();
	$("patternStatus").textContent = await window.api.pattern({ type: "save", name });
};
$("load").onclick = async () => {
	$("patternStatus").textContent = await window.api.pattern({ type: "load" });
};
for (const [id, type] of [
	["createPort", "create"],
	["deletePort", "delete"],
	["existingPort", "existing"],
])
	$(id).onclick = async () => {
		$("status").textContent = await window.api.virtualPort({ type, name: $("portName").value });
		await refresh();
	};
window.api.error((s) => {
	$("patternStatus").textContent = s;
});
$("play").onclick = () => action("play");
$("clear").onclick = () => action("clear");
async function refresh() {
	try {
		const p = await window.api.ports();
		for (const [id, list] of [
			["ins", p.inputs],
			["outs", p.outputs],
		]) {
			const old = $(id).selectedOptions[0]?.text;
			$(id).replaceChildren(new Option("None", -1), ...list.map((n, i) => new Option(n, i)));
			const index = list.indexOf(old);
			$(id).value = index >= 0 ? String(index) : "-1";
		}
		if (p.error) $("status").textContent = "Preview only · " + p.error;
	} catch (e) {
		$("status").textContent = e.message;
	}
}
$("settings").onclick = () => {
	$("ports").showModal();
	refresh();
};
$("close").onclick = () => $("ports").close();
$("refresh").onclick = refresh;
$("connect").onclick = async () => {
	$("status").textContent = await window.api.connect({ input: Number($("ins").value), output: Number($("outs").value) });
};
$("disconnect").onclick = async () => {
	await action("disconnect");
	$("status").textContent = "Preview mode · MIDI disconnected";
};
