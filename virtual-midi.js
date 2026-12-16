// Windows SDK adapter. Uses the locally installed vendor DLL, not a redistributed copy.
function createWindowsPort(name) {
	const koffi = require("koffi");
	const dll = process.arch === "x64" ? "teVirtualMIDI64.dll" : process.arch === "ia32" ? "teVirtualMIDI32.dll" : null;
	if (!dll) throw Error("virtualMIDI requires x64 or x86 Electron");
	const lib = koffi.load(process.env.VIRTUALMIDI_DLL || dll);
	const create = lib.func("__stdcall", "virtualMIDICreatePortEx2", "void *", [
		"str16",
		"void *",
		"uintptr_t",
		"uint32_t",
		"uint32_t",
	]);
	const send = lib.func("__stdcall", "virtualMIDISendData", "int", ["void *", "uint8_t *", "uint32_t"]);
	const close = lib.func("__stdcall", "virtualMIDIClosePort", "void", ["void *"]);
	let port = create(name, null, 0, 65535, 8 | 2);
	if (!port) throw Error("virtualMIDI could not create port; check driver and unique name");
	return {
		sendMessage(msg) {
			if (port && !send(port, Buffer.from(msg), msg.length)) throw Error("virtualMIDI send failed");
		},
		closePort() {
			if (port) {
				close(port);
				port = null;
			}
		},
	};
}
module.exports = { createWindowsPort };
