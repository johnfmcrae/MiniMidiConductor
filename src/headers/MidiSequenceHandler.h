//
// Created by John McRae on 2026-12-20.
//

#ifndef MINIMIDICONDUCTOR_MIDISEQUENCEHANDLER_H
#define MINIMIDICONDUCTOR_MIDISEQUENCEHANDLER_H

#include "./MidiConductorDeviceInterface.h"
#include "../structs/MidiEvent.h"
#include <vector>
#include <chrono>

#endif //MINIMIDICONDUCTOR_MIDISEQUENCEHANDLER_H

class MidiClock {
private:
    const uint16_t PULSE_PER_QUARTER_NOTE = 96;
    const uint16_t MILLISECONDS_PER_MINUTE = 60000;
    double millisecondsPerPulse;
    std::chrono::milliseconds absoluteStartTime_ms;
    int currentClockPulse;
    float ClockBPM;

public:
    MidiClock(float BPM);
    void SetBPM(float BPM);
    void StartClock();
    int GetCurrentClockPulse();
    int WaitForNextClockPulse();
    int GetNextClockPulse();
};

class SequencePlaybackHandler {
private:
    MidiClock *midiClock;
    MidiConductorDeviceInterface playbackDevice;

public:
    SequencePlaybackHandler();
    void SetBPM(float BPM);
    void PlayCurrentSequence(std::vector<MidiEvent> midiPlaybackEvents);
};