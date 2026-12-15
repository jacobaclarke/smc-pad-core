## 1. Review
- [x] User requested implementation. Use recommended bright default on opting in; retain dark-playing option.

## 2. Firmware and profile
- [x] Add the opt-in mode and compatible saved palette/brightness preferences, including editor support without invalidating v1 configurations.
- [x] Share effective key/channel resolution with TX; implement bounded RX state for note and presence feedback, isolated from performance, with no echo.
- [x] Integrate authoritative rendering, inactive bank updates and color-edit gesture; keep instrument/repeat/shift modes intact.
- [x] Document the Loopy bindings, per-clip Follow Actions, project/reconnect initialization, and isolated Skiff routing.

## 3. Verification
- [x] Test matching, wrong channel/note, transposition, Note On zero and nonzero Note Off release velocity, presence order, clears, cold start, bank changes, and local releases.
- [x] Test gesture release order, normal knob bank tap, snapshot persistence/backwards compatibility and zero editor-generated musical events.
- [x] Host suite, hardware-loop simulation with mocked BSP, and pi32v2 target build/pack.
- [ ] Physical iPhone + SMC-PAD trial, including preloaded clips and reconnect. Not flashed or hardware-verified.
