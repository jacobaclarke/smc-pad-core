## 1. Review
- [ ] Confirm playing-brightness default and approve the delta before implementation.

## 2. Firmware and profile
- [ ] Add the opt-in mode and compatible saved palette/brightness preferences, including editor support without invalidating v1 configurations.
- [ ] Share effective key/channel resolution with TX; implement bounded RX state for note and presence feedback, isolated from performance, with no echo.
- [ ] Integrate authoritative rendering, inactive bank updates and color-edit gesture; keep instrument/repeat/shift modes intact.
- [ ] Document the Loopy bindings, per-clip Follow Actions, project/reconnect initialization, and isolated Skiff routing.

## 3. Verification
- [ ] Test matching, wrong channel/note, transposition, Note On zero and nonzero Note Off release velocity, presence order, clears, cold start, bank changes, and local releases.
- [ ] Test gesture release order, normal knob bank tap, snapshot persistence/backwards compatibility and zero editor-generated musical events.
- [ ] Run host tests and target build; on a separately authorized hardware trial verify feedback with Loopy's on-screen controls, a paused preloaded clip, and an unplug/reconnect. Record actual test coverage; do not infer hardware success from host tests.
