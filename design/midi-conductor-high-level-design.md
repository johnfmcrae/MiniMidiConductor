# Midi Conductor High Level Product Design

Document layout:

- High-level product goal
- Description of Capabilities
- Core Functionality for Version 1
- Future Improvements
- Hardware and Software Considerations

## High-Level Product Goal

The vision for Midi Conductor is to be a standalone MIDI only sequencer, recorder, and playback device.

## Description of Capabilities

As with any sequencer, the core capabilities of Midi Conductor are:

- Record
- Edit
- Playback

It's a device that allows you to specify a pattern, make changes to that pattern, and play back the pattern.

The focus of the device is around recording performance, and playing back full songs. It is meant to operate as an arrangement tool, supporting different musical parts across different MIDI channels. It is targeted less towards simple loops performed on a single instrument and more towards arrangements for multiple instruments across a full song or musical piece.

## Core Functionality for Version 1

The basic version 1 of the Midi Conductor should allow users to record MIDI via an input device, make changes to that MIDI data, and play it back. The specifics for each are broken down by the three main capabilities:

### Record

The default method of generating MIDI data is intended to be via an input MIDI controller. An input controller could be a MIDI keyboard, drum set, or external sequencer.

Given that recording is the default mode for Midi Conductor, it is important for it to have a good punch in and replace functionality, as well as good BPM and transport control. A metronome would also be a useful addition.

Additionally, Midi Conductor should also support creation of MIDI via passive means. By passive, I mean specifying MIDI in a way that's not live recording. For example, you may be in a step sequencer mode where you can punch in one note in a sequence at a time. Or you may have a grid view, where you can toggle drum hits as being on or off.

Midi Conductor should also support quantization, but only if the level of quantization and quantized values can be controller in editing.

### Edit

At base, the edit mode for the Midi Conductor should support the record mode. If, for example, you'd like to change one note in a sequence you recorded, it should be easy to find and change that note.

Editing can become a more advanced feature in future versions of Midi Conductor. For example, it would be useful to be able to program patterns that are repeated in a specific order to construct a song.

### Playback

Playback for the base version of Midi Conductor should be fairly simple. There should be options to start from different places in a song, to toggle how the cursor works, so that it either pauses at the current location or returns to where it started from. There should also be options to loop either a full song or regions of a song.

## Future Improvements

Future improvements would involve building on the Record, Edit, Playback paradigm. For example,

### Algorithmic Generation

A feature where patterns can be generated stochastically.

### Diatonic and Creative Input Interfaces

Things like note to diatonic chord, arpeggios, inspiration from things like Music Mouse.

### Groove-Based Timing Adjustments

Ability to lay back a groove, for example on a snare or bass track, and to add randomness to velocity and timing in things like hi hats.

### Improved and Creative Editing

Ability to reverse, flip, or step patterns using a given scale or pattern. Automatic diatonic harmonizing, voice leading, and other harmonic techniques.

## Hardware and Software Considerations

One of the main goals with Midi Conductor is to make a standalone hardware device. A lot of the work for the product will be on the software side, but there should nonetheless be a standalone hardware interface. The hardware interface could exist as a desktop unit and/or a Eurorack module.

### Software Integration

At some point, Midi Conductor should also get software integration so that you can plug it into a computer and work with it. Some functionality that would be useful would include:

- Ability to upload MIDI files to the hardware
- Manage songs, settings, and files on the device via the computer
- A dedicated MIDI editor (like a DAW) that can be used with the device
- A virtual version of the device that can be used to control the hardware device directly

### Considerations for Version 1

The focus for version 1 should be on the hardware device. A user should not need a PC to user the device, it should be a useful and fully functional device in standalone format. The most useful and important software integration feature for version 1 should be the ability to export and import MIDI files. This could be over a direct PC-to-device connection or it could be through something like an SD card or USB drive.