# Clock and Timing Plan

One option is to use an event queue.

First, we define a struct to hold our MIDI messages, e.g.

```cpp
struct midiMessage {
    int channel;
    int note;
    int velocity;
    int durationTicks;
}
```

Then, we could store our messages in a vector:

```cpp
class MidiSequence {
public:
    std::vector<midiMessage> midiSequence;
}
```

Populating the sequence itself can happen via two means: by recording user input or by loading from file. Let's put the user input side aside for now and assume that we have some sequence in memory.

Playing the sequence would then happen in a central loop. This loop would use the internal clock and check the messages against that clock to call `out.send_message()` commands at the correct time,

```
loop (internal_clock):
    check(midiSequenceQueue)
    if(messageInQueue):
        if(currentMessageTime == internal_clock)
            sendMessage
            dequeueMessage
```

This is okay but we end up having to do a lot of checking. For example, say we have a note on event at t = 0, then a note off at the next quarter note, we would end up checking the current message time 96 times (internal clock pulse rate per quarter note) before we call note off. But maybe that's fine, maybe that's the nature of the clocking.

Answer to clocking question: yes, it's okay if the main clock loop runs every internal clock tick. Something does need to run that clock, after all.

## Version 2

For the main event loop, it's easier to store events in absolute time and as an array for the message command,

```cpp
struct MidiEvent {
    uint32_t tick;
    std::array<unit8_t, 3> noteBytes;
}
```

Where,

- `tick` is the absolute time from sequence start
- `noteBytes` contains the information for a `send_message` command, e.g. `{0x90|ch, note, vel} or {0x80|ch, note, 0}`

Now that we're in absolute time, we keep the events in a vector sorted by time, i.e. by `tick`.

```cpp
std::vector<MidiEvents> events;
```

Next, we play events by looking at the tick value.

```cpp
size_t next = 0;
void onTick(uint32_t now) {
    while (next < events.size() && events[next].tick <= now) {
        out.send_message(events[next].noteBytes);
        ++next;
    }
}
```

The `next` handles cases where we have multiple events on the same tick.

The check is what's important here. The caller will pass in the internal clock tick count and compare it to the tick value for the next note event. We check using `<=` so that if the caller's tick count drifts or misses a tick, we still catch the event (more on that below).

### Example

Say you have the following example sequence: a C and an E then a G,

```
index  tick  message
  0      0   Note On  C
  1      0   Note On  E
  2     96   Note Off C
  3     96   Note Off E
  4     96   Note On  G
  5    192   Note Off G
```

Playback would work out like this:

```
onTick(0):   next=0  ev[0].tick 0 <= 0 yes -> send On C,  next=1
                     ev[1].tick 0 <= 0 yes -> send On E,  next=2
                     ev[2].tick 96 <= 0 no -> return
onTick(1):   next=2  96 <= 1 no -> return
...                  (one failed check per tick)
onTick(95):  next=2  96 <= 95 no -> return
onTick(96):  next=2  96 <= 96 yes -> Off C, next=3
                     96 <= 96 yes -> Off E, next=4
                     96 <= 96 yes -> On G,  next=5
                     192 <= 96 no -> return
onTick(192): next=5  192 <= 192 yes -> Off G, next=6
                     next == size -> stop
```

### Late tick handling

As mentioned above, we use `<=` instead of `==` to handle cases where an input tick (`now` value) is late. For example if the tick value goes 94, 95, 97, we would still catch it and call the `send_note` command,

```
onTick(97):  next=2  96 <= 97 yes -> Off C, Off E, On G (1 tick late)
                     192 <= 97 no -> return
```

## Time Handling

Recall the main note event function:

```cpp
size_t next = 0;
void onTick(uint32_t now) {
    while (next < events.size() && events[next].tick <= now) {
        out.send_message(events[next].noteBytes);
        ++next;
    }
}
```

This requires the current time, `now`. Time here is in terms of ticks or pulses. Remember the MIDI definitions:

| Term | Definition |
|---|---|
| PPQN | Pulse per quarter note |
| MIDI Clock | synchronization clock, runs at a rate of 24 per quarter note (PPQN) |
| beat | 6 MIDI Clocks |
| song position pointer | the number of MIDI beats elapsed since the start of the song |
| internal clock | time-base used internal to the system, typically 96 pulses per quarter note, or 4 pulses per MIDI clock |

So the `now` time should be in terms of a tick or clock pulse (N.B. from now on I'm going to say "clock pulse"). We'll need to get the real current time then convert it to a pulse. Should do the time handling in another class

120 BPM, beat duration = 60 / BPM = 0.5 sec = 500 ms
1 pulse = 500 / 96 = 5.20833
1 pulse = (60 * 1000) / (BPM * PPQN)  -> ms / (BPM * PPQN)
1 pulse = mspm / (BPM * PPQN)

Pulses since start (v2)

- now = current time - time at start (ms)
- pulses = now (ms) / conversion (ms/pulse)

Check: 

- 96 PPQN
- 1 quarter note
- 120 BPM
- Expected pulses for 1 quarter note = 96
- Expected duration for 1 quarter note = 500 ms
- Input: 500, output: 96
- ms/pulse = 500 / 96 = 5.20833
- pulses in one beat = 500/5.20833 = 96
- duration for 1 quarter note = 60000 / 120 = 500
- ms/pulse = (60000 / 120) / 96 = 60000 / (BPM * PPQN)

## MIDI Clock Class

members

- BPM
- Start time (absolute)
- Time since start (relative)
- Pulses since start (relative)

methods

- get pulse since start
- set BPM
- get BPM

## Playback Class

name ideas

- sequencer
- playback

members

- midi device interface
- current time (in terms of ticks)
- possibly some clock settings

- init
- play sequence
  - Receives vector of events
  - Plays using the device interface