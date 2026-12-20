(() => {
  let onState = () => {};
  let nextId = 0;
  const pending = new Map();
  window.__JUCE__.backend.addEventListener("state", state => onState(state));
  window.__JUCE__.backend.addEventListener("__juce__complete", ({ promiseId, result }) => {
    const resolve = pending.get(promiseId);
    if (resolve) { pending.delete(promiseId); resolve(result); }
  });
  function invoke(name, ...params) {
    const resultId = nextId++;
    return new Promise(resolve => {
      pending.set(resultId, resolve);
      window.__JUCE__.backend.emitEvent("__juce__invoke", { name, params, resultId });
    });
  }
  window.api = {
    state: callback => { onState = callback; window.__JUCE__.backend.emitEvent("ready", {}); },
    action: action => { window.__JUCE__.backend.emitEvent("action", action); return Promise.resolve(); },
    error: () => {},
    ports: () => invoke("ports"),
    connect: config => invoke("connect", config),
    virtualPort: async () => "MIDI notes are sent to the DAW",
    pattern: request => invoke("pattern", request)
  };
})();
