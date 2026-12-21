//
// Created by John McRae on 2026-12-20.
//

#ifndef MINIMIDICONDUCTOR_MIDISEQUENCEHANDLER_H
#define MINIMIDICONDUCTOR_MIDISEQUENCEHANDLER_H

#endif //MINIMIDICONDUCTOR_MIDISEQUENCEHANDLER_H

#include "./MidiConductorDeviceInterface.h"
#include "../structs/MidiEvent.h"
#include <vector>
#include <chrono>

class MidiClock {
private:
    const uint16_t PULSE_PER_QUARTER_NOTE = 96;
    const uint16_t MILLISECONDS_PER_MINUTE = 60000;
    double millisecondsPerPulse;
    std::chrono::milliseconds absoluteStartTime_ms;
    float ClockBPM;

public:
    MidiClock(float BPM);
    void startClock();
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