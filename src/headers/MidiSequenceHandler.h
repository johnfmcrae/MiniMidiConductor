//
// Created by John McRae on 2026-12-20.
//

#ifndef MINIMIDICONDUCTOR_MIDISEQUENCEHANDLER_H
#define MINIMIDICONDUCTOR_MIDISEQUENCEHANDLER_H

#endif //MINIMIDICONDUCTOR_MIDISEQUENCEHANDLER_H

#include "./MidiConductorDeviceInterface.h"
#include "../structs/MidiEvent.h"
#include <vector>

class MidiClock {
private:
    int ClockBPM;

public:
    MidiClock();
    int GetCurrentClockPulse();
};

class SequencePlaybackHandler {
private:
    MidiConductorDeviceInterface playbackDevice;
    int currentClockPulse;

public:
    SequencePlaybackHandler();
    void playCurrentSequence(std::vector<MidiEvent> events);
};