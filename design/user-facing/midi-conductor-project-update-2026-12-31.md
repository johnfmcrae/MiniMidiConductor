# Midi Conductor Project Update, December 31, 2026

The Midi Conductor software project has not reached the complete set of Milestone 1 goals. However, the core clock, playback, and recording capabilities are in place.

## Summary

Complete in this version:

- Clock with time in MIDI standard pulse per quarter note
- Ability to set clock BPM (beats per minute)
- Ability to play back a vector of MIDI notes
- Ability to record MIDI notes in a vector
- Device interface that abstracts the libremidi library

Not yet complete:

- Comprehensive console or graphical user interface. A series of basic console app tests can be run, but they do not have the complete set of user-facing functionalities required for the complete milestone 1 requirements
- Ability to add MIDI events to an existing recorded sequence
- Ability to undo and redo last recorded sequence
- Configuration of the connected MIDI device/port
- Sending and receiving MIDI clock and transport (start/stop/pause) messages

## High-Level Architecture and Development Plan

The high-level software architecture for the milestone 1 requirements is as follows:

```no-lang
            +-------------------+
            |        UI         |   CLI or GUI
            +---------+---------+
                      |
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
   |            Midi device interface              |
   +-----------------------+-----------------------+
                           |
                 libremidi backend
```

The rough development plan for these components is:

1. Custom event type, Midi device interface, basic playback of a hard-coded file
2. Playback class
3. Clock
4. Recorder
5. Transport and state machine
6. Undo/redo
7. UI improvements

At this point, steps 1 through 4 are substantially done. There is still some additional refactoring work and clean up to do at this point. Further changes to the layers written so far will also be made during steps 5 to 7.