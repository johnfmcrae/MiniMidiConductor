# MIDI Conductor: High-Level Architecture

A starting sketch for Milestone 1 (software only, Mac/Linux, libremidi). It is meant to be filled in, not followed to the letter.

## Guiding rules

- **Core logic is platform-agnostic.** Recording, sequence data, transport and clock know nothing about libremidi, ALSA or the UI. This keeps the later Teensy port to "write a new backend".
- **Own event type.** `libremidi::message` never crosses into the core.
- **One timing authority.** The playback/clock thread owns time; everything else asks it.

## Components

```
            +-------------------+
            |        UI         |   CLI or GUI
            +---------+---------+
                      | commands / state snapshots
            +---------v---------+
            |    Controller     |   state machine: Idle / Recording / Playing
            +--+------+------+--+
               |      |      |
   +-----------v-+ +--v----------+ +-v-------------+
   |  Recorder   | |  Sequence   | | Transport &   |
   |             | |  + History  | | Clock         |
   +------+------+ +-------------+ +-------+-------+
          ^                                |
          | events in              events / clock / start-stop out
   +------+--------------------------------v-------+
   |         MidiPort interface (our own)          |
   +-----------------------+-----------------------+
                           |
                 libremidi backend (now)
                 Teensy backend (later)
```

| Component | Responsibility |
|---|---|
| **Event type** | Our own struct: timestamp (ticks or µs), status, data bytes, channel. Shared by everything. |
| **MidiPort interface** | List devices, open/close, send, receive callback, hotplug notifications. |
| **libremidi backend** | Implements `MidiPort`. Converts to/from our event type. Hotplug via libremidi's observer. |
| **Sequence** | Ordered list of events plus derived info (duration, active channels). |
| **History** | Undo/redo stack of sequence snapshots (or of "take" layers). |
| **Recorder** | Timestamps incoming events relative to transport start and builds a new take. On stop, merges the take into the sequence (add mode is cumulative). |
| **Transport & Clock** | Play/stop/record, BPM, sends MIDI Start/Stop and 24 PPQN clock, and schedules events to the output port during playback. |
| **Controller** | Owns app state, validates commands (e.g. can't record with no device), coordinates the others. |
| **UI** | Shows device list and selection, play/record status, duration, active channels; sends commands. |

## Data flow

**Record:** device → backend callback → convert to event → Recorder (timestamp vs. transport start) → take buffer → on stop, push current sequence to History and merge take into Sequence.

**Playback:** Play → Transport sends MIDI Start → clock thread walks Sequence from the beginning, sending due events and clock ticks → Stop sends MIDI Stop, all-notes-off, and resets to the start.

**Add mode:** playback and recording run at the same time. Existing events play out while new input is captured into a take.

**UI:** reads a snapshot of controller state (mode, duration, channels, device) on a refresh tick. It does not touch live buffers directly.

## Threads (first guess)

- MIDI input callback thread (from libremidi)
- Transport/clock thread (time-critical)
- UI/main thread

Hand-off between them should be lock-free or short-lock (for example a single-producer queue from input to Recorder).

## Open questions

- Timestamp unit: ticks (BPM-relative) or wall-clock µs? Affects what happens if BPM changes after recording.
   - Definitely want timestamps to be clock-relative so that I can change BPM easily
- Undo granularity: snapshot the whole sequence, or keep takes as separate layers?
   - Every record buffer should be undoable
- Should playback send recorded events on their original channels only, or allow re-routing?
   - For V1, no re-routing required
- Input and output: same device, or separately selectable?
   - For V1, same device
- Do we echo/thru input to the output while recording?
   - I don't think this will be necessary for now, I expect the input device will do this
- Count-in or metronome before recording?
   - Yes, we need some support for this for sure, need to think about easiest way to do this
- What happens on device unplug mid-recording or mid-playback?
   - Whatever is easiest, probably just abort/stop playback or recording

### Deferred

- CLI first, or straight to a GUI? (Which GUI toolkit, if so?)
- Clock jitter target, and how to measure it on the Pi 3 vs. Mac.
- Packaging for the installer deliverable (static linking? `.dmg` / `.deb` / AppImage?)
- Memory budget: 10 minutes of dense MIDI is small, but preallocate or grow?

## Rough build order

1. Event type + `MidiPort` interface + libremidi backend (list, open, echo input)
2. Sequence + Recorder (record, print summary)
3. Transport & Clock (play back, BPM, Start/Stop/clock out)
4. Add mode + undo/redo
5. UI polish, device selection, hotplug
6. Packaging and demo
