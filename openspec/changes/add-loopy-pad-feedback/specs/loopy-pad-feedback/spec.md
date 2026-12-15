## ADDED Requirements

### Requirement: Same-key authoritative feedback
In the opt-in Loopy layer the controller SHALL match feedback to the emitted root note and MIDI channel and SHALL retain app play state independently of physical pad presses.

#### Scenario: Feedback when the controller was not touched
- **GIVEN** Pad 1 sends note 36 on channel 15 and Loopy's Play/Stop binding targets it
- **WHEN** Loopy sends Note On 36 with nonzero velocity on channel 15
- **THEN** Pad 1's play-enabled flag is set, no MIDI is transmitted, and the corresponding message on channel 1 cannot change it.

#### Scenario: Release and redraw
- **GIVEN** a play-enabled clip with known content
- **WHEN** the physical pad is released or the visible bank changes away and back
- **THEN** the stored LED state remains authoritative; a matching host Note Off or velocity-zero Note On instead marks it paused.

### Requirement: Content and playback are independent
The controller SHALL distinguish empty/unknown from known paused clips by an explicit per-clip presence message, and SHALL offer dark-playing and bright-playing policies.

#### Scenario: Presence crosses a play update
- **GIVEN** a matching Note On already enabled playback
- **WHEN** a channel 16 presence CC for the slot arrives with value 127
- **THEN** playback stays enabled; a subsequent host Note Off displays the selected hue dimmed, at about one eighth brightness.

#### Scenario: Cleared or never initialized
- **GIVEN** an empty, cleared, or not-yet-initialized slot
- **WHEN** a zero-velocity play update arrives
- **THEN** it stays dark; a Clear Clip presence CC of 0 clears stored occupancy and play state. Unknown occupancy is not synthesized from a stopped binding.

### Requirement: Color editing without launching
The Loopy layer SHALL let a KNOB BANK hold plus a pad tap cycle that pad's hue without emitting notes, changing banks or altering the clip's play/content state.

#### Scenario: Release modifier first
- **GIVEN** KNOB BANK is held before touching pad 1
- **WHEN** the user taps the pad, releases KNOB BANK, then lifts the pad
- **THEN** the hue advances once, is previewed, then returns to state-dependent brightness; no Note On, pressure, Note Off, or knob-bank advance escapes the edit gesture.

#### Scenario: Ordinary controls
- **GIVEN** the gesture is not used
- **WHEN** the user taps KNOB BANK alone or plays on the dedicated Skiff bank
- **THEN** ordinary bank selection and performance controls continue to work, and clip feedback never overwrites the Skiff display.

### Requirement: Recording overrides clip playback
Bank A SHALL accept channel 16 CC36–51 (recording) and optionally CC70–85 (overdub), each ordered pad 1–16, with 127 for begin and 0 for finish. Render overdub amber before recording red before the normal play/content state. Clearing a slot clears all flags. The default Loopy playing policy is bright; dark-playing remains selectable.

#### Scenario: Play while recording
- **GIVEN** a red recording clip
- **WHEN** its play binding turns on and Finish Initial Record marks it occupied
- **THEN** it stays red until Finish Record; it then returns to its selected playing color without requiring another play event.
