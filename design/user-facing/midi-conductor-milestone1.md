# Midi Conductor: Milestone 1

Specifies the requirements, scope, and deliverables for the first development milestone of the "Midi Conductor" standalone MIDI sequencer project. This version is software only, with no external hardware support.

## Deadline

Deliverables due end of December 31, 2026

## Requirements

What the software needs to do to satisfy this milestone.

### Record MIDI

- Ability to record MIDI from a USB MIDI device
- Recording captures all MIDI channels from the input device
- Ability to add MIDI to existing sequence without overwriting; adding is cumulative
- Ability to record at least 10 minutes of MIDI data
- Ability to undo or redo last recording

### MIDI Playback

- MIDI sequence data is sent to the connected external USB MIDI device
- Includes play and stop controls of the MIDI sequence, where:
  - Stop returns to the start of the sequence
  - Play always begins at the start of the sequence

### User Interface

The user interface (UI) for this version of the MIDI conductor can be either a graphical UI or a command line interface.

- Play, pause, and record controls
- Undo and redo last recording
- Indication of playback vs. recording
- Indication that MIDI has been recorded, showing
    - Time (duration) of sequence
    - Channels with active MIDI
- UI display of connected USB MIDI device
- Ability to choose connected USB MIDI device if multiple are available

### Synchronization

- Acts as master clock
- Sends MIDI transport messages
- Ability to set BPM

## Scope Limitations

The following are out of scope for this milestone:

- Deployment on a standalone hardware device (e.g. microcontroller)
- Ability to use Midi Conductor as a MIDI device in third party software applications
- File I/O: loading or saving standard MIDI files
- Advanced transport controls, such as pausing and resuming or navigating the play position in a sequence
- Using an external clock or responding to external transport commands
- MIDI sequence editing
- Note quantization

## Deliverables

- Mac or Linux installer for the Midi Conductor app
  - Installer should be standalone and not require any developer tools to run
  - Does not require software signing (security warning screens are okay)
- A demo of the Midi Conductor capabilities, which should show:
  - Recording MIDI input with multiple channels
  - Playing back the recorded MIDI
- Demonstration that the requirements in this document are met by the app
