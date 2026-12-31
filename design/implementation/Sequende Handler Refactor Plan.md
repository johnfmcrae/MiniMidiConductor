# Sequence Handler Refactoring Plan

Initial thoughts:

- Pull out the clock so that it's shared by both the playback and recording handlers
  - Move the BPM setter into the clock class and out of the recording and playback classes
- Possibly make a class for sequence handling that owns the clock, recording, playback, and device
- Add catch blocks where errors are thrown

Classes under review at this point:

- Clock
- Playback handler
- Recording handler
- Device interface

Bonus:

- Add more robust functionality to the device interface class:
  - Detect available devices
  - Select device