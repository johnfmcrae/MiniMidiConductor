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