# Milestone 1 Initial Notes

Main areas of code:

- recording and playback: includes data container
- UI
- clock and sync
- time control

To look into:

How to run a MIDI clock, handle MIDI time

For example, here's how I am running the MIDI output test:

```cpp
for (auto i = 0; i < 8; i++)
{
    // Note on: channel 1, middle C (60), velocity 100
    out.send_message(0x90, 60, 100);
    std::this_thread::sleep_for(std::chrono::milliseconds(500));
    // Note off
    out.send_message(0x80, 60, 0);
}
```

There's an event, then a sleep, then an event.

So what I will need is a system that represents notes with time. Let's say I record a monophonic line,

```
Note:           C4  rest D4  rest
Duration (ms):  100 100  200 100
```

Assumption: any note is unique. A note cannot be on twice at any given instant, it should collapse to being on once. But in the polyphonic case, different notes can be on at a given time.

Any note can be thought of using a timing diagram as well:

```
C4  ___|¯¯¯¯¯|____|¯¯|___
C#4 _____________________ 
D4  ___|¯¯¯¯¯|____|¯¯|___
etc.
```

How will playback work in practice? I imagine there will have to be some base internal clock. Then, on each clock tick, do we check the list of notes to see if there is a rising or falling edge? But what will that look like, a big loop where I check at every point for timing edges? That seems inefficient, but there must have to be some way of keeping track of time while the app is running?

What are other software systems that need to do this type of clock synchronization and timing? What is the standard way to handle this in software? How is this usually done in C++ and what resources should I look at?

Some thoughts from Claude:

- The standard approach is an event list plus a scheduler.
- Playback = "sleep until the next event."
- Hand off to the system scheduler where you can.
- Keep threads separate. [Meaning timing should be on its own thread]

## Back to Architecture

Now that I've done some digging on the clock and playback code, I anticipate breaking the architecture down into something like

- Message event list handler: involves the midi message struct(s), loading, and sorting messages
- Message scheduler: the core clock source that runs the internal clock, receives the list of midi messages, and runs the messages based on timing
- Device interface layer: handles the device and sends things like real time events for start, stop, continue, as well as sends things like `send_message` and receive message commands
- UI layer: more details to come here

Version 2:

- Message event list handler
- Message playback scheduler (move transport events into this layer)
- Message recorder
- Device interface/wrapper
- UI

Also consider threading:

1. Playback thread (time-critical)
2. Input callback thread (need to look into this on the libre midi side)
3. UI thread

## References

https://gameprogrammingpatterns.com/event-queue.html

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

Design patterns and concepts to review:

- Callbacks
- Threading in C++
- Memento pattern (for undo)
- Command pattern
- State machine
- Possibly factory (idk)
- Also need dependency inversion somewhere around the MIDI port interface


## Rough build order

1. Event type + `MidiPort` interface + libremidi backend (list, open, echo input)
   - Review dependency inversion for device interface
2. Sequence + Recorder (record, print summary)
3. Transport & Clock (play back, BPM, Start/Stop/clock out)
4. Add mode + undo/redo
5. UI polish, device selection, hotplug
6. Packaging and demo

V2

1. Event types, MIDI interface, basic playback of a hard-coded file
2. Playback class
3. Clock
4. Recorder
5. Transport and state machine
6. Undo/redo
7. UI improvements

## Step 1 Plans

For this, I want:

- Hard code a MIDI message
- Play it on a MIDI device, e.g. the Digitakt

But the message should go through a MIDI interface layer first

# December 31 Recap

Not going to get through the whole list of deliverables. But, at this point I am through stages 1 to 3 of the build V2 order. Makes sense to follow the next steps at this point. I should also:

- do some refactoring
- write up a description of what is and isn't done at this point (and send to Liam)
- possibly make a diagram for the above
