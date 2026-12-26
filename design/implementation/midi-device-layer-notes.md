# MIDI Device Layer Notes

Returned from device info:

```
-- Device info --
Manufacturer  : Apple Inc.
Product       : 
Serial        : 
Device name   : IAC Driver
Port name     : Bus 1
Display name  : IAC Driver Bus 1
```

Device properties to track:

- Device ID (generate and make unique)
- Device name
- Port name
- libremidi output port
- libremidi input port

## Monitoring

https://www.snoize.com/MIDIMonitor/

## Receiving Messages

- device interface layer should only be responsible for receiving each event
- caller (recording layer probably) should be in charge of starting the recording and adding each message received from the interface into a vector

libremidi Midi 1 example:

```cpp
// Set the configuration of our MIDI port
// Note that the callback will be invoked from a separate thread,
// it is up to you to protect your data structures afterwards.
// For instance if you are using a GUI toolkit, don't do GUI actions
// in that callback !
auto my_callback = [](const libremidi::message& message) {
  // how many bytes
  message.size();
  // access to the individual bytes
  message[i];
  // access to the timestamp
  message.timestamp;
};

// Create the midi object
libremidi::midi_in midi{ 
  libremidi::input_configuration{ .on_message = my_callback } 
};

// Open a given midi port. 
// The argument is a libremidi::input_port gotten from a libremidi::observer. 
midi.open_port(/* a port */);
// Alternatively, to get the default port for the system: 
if(auto port = libremidi::midi1::in_default_port())
  midi.open_port(*port);

// Note that only one port can be open at a given time on a midi_in or midi_out object.
```

Order of operations

- event occurs -> triggers callback in device interface layer
- callback receives event and adds to a ~~MidiEvent struct~~ byte array, sends it to the caller
- event is received by the caller, e.g. using something like an observer pattern or another callback
- caller is the recording handler, which gets the event and knows the current pulse
- recording handler adds the event and the pulse to the vector of events

Notes from above

- The recording handler needs to have knowledge of the clock, it could own a clock which runs while recording is active
  - the clock may need to be in its own thread for this to work correctly
- Need to have a way to receive an event from the device layer at any point
  - observer
  - callback
- public methods for the recorder should be
  - start recording
  - stop recording
  - get recorded events

Observer (roughly speaking):

- Device interface acts as the publisher, it has the information being sent out
- Device interface owns a subscriber
- The subscriber is the recording manager 

So in this scheme, the device interface would own the recording manager, which is backwards from how I pictured it before. It also seems wrong that a lower level object would own a higher level one. 

Callback:

- Recording handler has a function that is passed into the device manager

Pointer:

Come to think of it, all I really need is to get *out* the data that the midi device interface receives. So maybe I could just use a pointer-- well, but then again I still need to detect when the event occurs in order to do something with the data when I get it. I need to know when the event occurred so that I can assign a pulse to the MidiEvent

Back to callbacks:

It looks like the STL function, `std::function` can accept a callback with a return type, e.g.

```cpp
// store a call to a data member accessor
std::function<int(Foo const&)> f_num = &Foo::num_;
std::cout << "num_: " << f_num(foo) << '\n';
```

Recap

So, it's looking like we'll have:

```cpp
class RecordingHandler {
private:    
    MidiClock midiClock;
    MidiConductorDeviceInterface playbackDevice;
   
public:
    void StartRecording();
    void StopRecording();
    std::vector<MidiEvent> GetRecordedEvents();    
};
```

And the existing `MidiConductorDeviceInterface` will have a method that accepts a callback for receiving a byte array. I guess this will be passed in as part of the setup in `StartRecording()`. Additionally, the device interface also needs to define its own callback to satisfy the libremidi `.on_message` callback.

Another update:

- Pass a `std::function` from the recording handler into the device layer
- The device layer receives the function handle in a `StartListening` method
- The `StartListening` method needs to handle conversion from the libremidi note_bytes character array to the Midi Conductor noteBytes int array. This can be done in the lambda used to init the midi_in object.
- The midi_in object itself should outlive the `StartListening` method and should be owned by the device layer as a member
- The members of the recording handler need to be managed with proper thread safety

Data flow:

- Device triggers an event
- Lambda receives the event as a libremidi message. Lambda converts the message to a noteByte array.
- The noteByte array is sent to the caller via the callback that was passed in

## Questions

The libremidi `message` struct is contains the following:

```cpp
struct message
{
  midi_bytes bytes;
  int64_t timestamp{};
  // etc.
}
```

Meaning it has both the note bytes and a timestamp. Is it better for me to use the timestamp from the libremidi struct or to generate my own timestamp on receiving a message? I'm inclined towards the latter but it's worth thinking about.

Answer: yes, use the MidiClock