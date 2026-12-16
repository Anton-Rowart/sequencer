const $ = (id) => document.getElementById(id),
	action = (type, extra = {}) => window.api.action({ type, ...extra });
let pads = [],
	mode = 0,
	trackColors = [],
	palette = [];
const leds = [];
function build(m) {
	mode = m;
	pads = [];
	$("grid").replaceChildren();
	for (let t = 0; t < m; t++) {
		const group = document.createElement("div");
		group.className = "track";
		const color = document.createElement("button");
		color.className = "track-color";
		color.setAttribute("aria-label", `Track ${t + 1} color`);
		color.onclick = () => chooseColor(t);
		group.append(color);
		pads[t] = [];
		for (let s = 0; s < 64 / m; s++) {
			const b = document.createElement("button");
			b.className = "pad";
			b.setAttribute("aria-label", `Track ${t + 1}, step ${s + 1}`);
			b.onclick = () => action("pad", { t, s });
			group.append(b);
			pads[t].push(b);
		}
		$("grid").append(group);
	}
}
function chooseColor(t) {
	$("swatches").replaceChildren(
		...palette.map((c) => {
			const b = document.createElement("button");
			b.style.background = c.hex;
			b.setAttribute("aria-label", c.hex);
			b.onclick = () => {
				action("color", { t, value: c.id });
				$("colorDialog").close();
			};
			return b;
		}),
	);
	$("colorDialog").showModal();
}
$("colorClose").onclick = () => $("colorDialog").close();
for (let i = 0; i < 8; i++) {
	const l = document.createElement("div");
	l.className = "led";
	$("leds").append(l);
	leds.push(l);
}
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
window.api.state((s) => {
	if (mode !== s.mode) build(s.mode);
	palette = s.palette;
	trackColors = s.colors;
	$("mode").value = String(mode);
	if (!drag && $("bpm").hidden) {
		bpm = s.bpm;
		draw();
	}
	s.steps.forEach((r, t) => {
		const hex = palette.find((c) => c.id === trackColors[t]).hex;
		$("grid").children[t].style.setProperty("--track-color", hex);
		r.forEach((v, i) => {
			pads[t][i].classList.toggle("on", v);
			pads[t][i].setAttribute("aria-pressed", v);
		});
	});
	leds.forEach((l, i) => l.classList.toggle("on", s.current >= 0 && s.current % 8 === i));
	$("play").textContent = s.running ? "STOP" : "START";
	document.getElementById("version").textContent = `v${state.version}`;
});
$("mode").onchange = () => {
	const value = Number($("mode").value);
	if (confirm("Changing mode clears the current pattern. Continue?")) action("mode", { value });
	else $("mode").value = String(mode);
};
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
