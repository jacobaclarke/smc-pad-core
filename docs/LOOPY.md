# Loopy Pro clip LEDs (Bank A)

This fork adds an **opt-in** clip-launch layer. No changes to the FM-1 are required. Build with `make firmware`; the local package is `build/app.bin`. A build and the host tests are not proof of operation on a physical unit. Use only a compatible SMC-PAD/bootloader; do not install an app image on stock hardware based on this guide.

## Enable and map one clip

1. With this firmware running, connect the pad to the fork's `tools/web-configurator.html` on a desktop browser with Web MIDI/SysEx. Under **Pad LED mode**, choose **Loopy Bank A – bright playing** (or **dark playing**). Use **Save to Flash** to retain your selection. Existing profiles default to their previous Local/Host mode, and keep their mapping/calibration. This mode temporarily makes Bank A's launch pads single, momentary notes; it doesn't rewrite their stored chord/toggle settings. Bank B–D are instrument banks.
2. In Loopy's **Control Settings**, turn on **Feedback Enabled** for the SMC-PAD. Learn Clip 1 **Play/Stop** from Bank A, Pad 1. Match the note actually sent: by default note 36 on channel 1. For a rig with Skiff, set all 16 Bank A pad channels to 15 *before* learning, leave transpose/scale off, and use a separate channel for the FM-1. Physical pad presses and releases do not themselves decide the LED state.
3. Add clip **Follow Actions → Send MIDI Message** targeting **the SMC-PAD output**, channel **16**. For pad number `n` (1–16):

| Event or binding | Message | Pad 1 | Pad 16 |
|---|---|---|---|
| Play/Stop binding feedback | Same note and channel as pad; Note On > 0 enables, Note Off or Note On 0 disables | Note 36 by default | Note 51 by default |
| Finish Initial Record / Clear Clip | CC `19+n`, value **127** for present / **0** for empty | CC20 | CC35 |
| Begin Record / Finish Record | CC `35+n`, **127** / **0** | CC36 | CC51 |
| Optional Begin Overdub / Finish Overdub | CC `69+n`, **127** / **0** | CC70 | CC85 |

Use CC actions that send a **single value**, not a momentary pulse that sends both 127 and 0. Non-endpoint values are ignored. Overdub (amber) takes precedence over record (red), then play (full selected hue, or off in dark-playing mode), then known recorded but stopped (1/8 hue). A clear removes all four flags for that slot. Stopping Loopy's master clock does not necessarily disable the clip. The pad does not listen for global transport to infer clip state.

4. Test from **the iPhone screen**, not just the physical pad: record Clip 1 → red; finish and play → green initially; stop the clip → dim green; clear → off. Add the optional overdub actions for amber. Loopy must send each state: play feedback alone cannot distinguish a stopped recording from an empty clip. On boot all clip flags start unset. For a preloaded project, a project switch, or a reconnect, send the **actual** status for each slot (clear empty slots, mark recorded ones present, then restore play/record/overdub as appropriate). Set up project-specific Load Project actions or a manual resync if needed. No automatic grid query is performed.
5. Hold **KNOB BANK**, tap a pad to cycle and preview its hue, then release. This doesn't send a note or advance the knob bank. A tap of KNOB BANK alone still advances the knob bank. **Save to Flash** explicitly to retain hues; no clip or performance activity writes flash. Release the modifier to return to the live clip display.

## Skiff routing

Keep Loopy control bindings and their return messages off the synth track. USB/BLE feedback is consumed at the pad; it is not retransmitted. The pad's *outgoing* notes still use its performance outputs, so configure the receiving channels/routes accordingly. Don't use a catch-all MIDI-thru path or Skiff's all-channel selected-track setting for this split. Bank B can address a Skiff track with notes and CC7 (level), CC74 (brightness) and CC91 (reverb). See [Skiff MIDI](https://github.com/illuminus5/skiff#midi-implementation).

See also [Loopy MIDI State Feedback](https://loopypro.com/manual/midi-state-feedback/) and [Follow Actions](https://loopypro.com/manual/follow-actions/).
