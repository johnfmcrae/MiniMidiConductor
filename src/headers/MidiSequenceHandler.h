//
// Created by John McRae on 2026-12-20.
//
#pragma once

#include "./MidiConductorDeviceInterface.h"
#include "../structs/MidiEvent.h"
#include <vector>
#include <chrono>
#include <thread>
#include <mutex>

class MidiClock {
private:
    const uint16_t PULSE_PER_QUARTER_NOTE = 96;
    std::chrono::duration<double, std::milli> millisecondsPerPulse;
    std::chrono::time_point<std::chrono::steady_clock> absoluteStartTime;
    int currentClockPulse;
    float ClockBPM;

public:
    MidiClock();
    void SetBPM(float BPM);
    void StartClock();
    void WaitForNextClockPulse();
    int GetCurrentClockPulse();
    int GetClockPulseSinceStart();
};

class SequencePlaybackHandler {
private:
    MidiClock midiClock;
    MidiConductorDeviceInterface playbackDevice;

public:
    SequencePlaybackHandler();
    void SetBPM(float BPM);
    void PlayCurrentSequence(std::vector<MidiEvent> midiPlaybackEvents);
};

class RecordingHandler {
private:
    MidiClock midiClock;
    MidiConductorDeviceInterface playbackDevice;
    std::vector<MidiEvent> recordedEvents;
    std::mutex eventMutex;

public:
    RecordingHandler();
    void SetBPM(float BPM);
    void StartRecording();
    void StopRecording();
    void ReceiveNoteEvent(std::array<int, 3> receivedNoteBytes);
    std::vector<MidiEvent> GetRecordedEvents();
};
