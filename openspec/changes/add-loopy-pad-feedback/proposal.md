## Why
The existing host LED handler checks the configured note in the visible bank but ignores its MIDI channel. Local pad releases and bank redraws can overwrite the display even if Loopy Pro still has a clip play-enabled. A Boolean Play/Stop binding alone cannot distinguish a stopped recorded clip from an empty slot.

## What changes
- Add an opt-in Loopy layer for the 16 clip launchers on Pad Bank A. Accept feedback on the same effective note and channel learned by Loopy. Keep clip state separate from physical pad-down state.
- Add an independent, optional content-present signal. Show known recorded, stopped clips at low brightness. Offer both off and bright playing indications; confirm the desired default before implementation.
- Hold KNOB BANK and tap a pad to cycle and preview its color without playing a note or changing banks. Save color choices, not clip state.
- Provide a binding sheet and a one-pad hardware acceptance check. Preserve non-Loopy modes and other pad banks for instruments such as Skiff.

## Capabilities
### New Capabilities
- `loopy-pad-feedback`: authoritative, same-key clip lighting and a non-playing color editor.
### Modified Capabilities
- None; existing Local and Host modes remain available.

## Impact / non-goals
Firmware, RGB/configurator settings, host tests and user guide only. No firmware installation, new bootloader, grid discovery, automatic Loopy project inspection, or Skiff firmware change. The feedback channel must not be forwarded to a synth.
