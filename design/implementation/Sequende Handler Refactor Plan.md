# Sequence Handler Refactoring Plan

Initial thoughts:

- Pull out the clock so that it's shared by both the playback and recording handlers
- Possibly make a class for sequence handling that owns the clock, recording, playback, and device
