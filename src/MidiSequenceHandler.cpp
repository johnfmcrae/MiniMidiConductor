//
// Created by John McRae on 2026-12-20.
//
#include "./headers/MidiSequenceHandler.h"
#include <chrono>
#include <ctime>

using namespace std::chrono;

MidiClock::MidiClock(float BPM) : ClockBPM(BPM) {
    millisecondsPerPulse = MILLISECONDS_PER_MINUTE / (BPM * PULSE_PER_QUARTER_NOTE);
}

void MidiClock::startClock() {
    const auto now = steady_clock::now();
    absoluteStartTime_ms = time_point_cast<milliseconds>(now).time_since_epoch();
}

int MidiClock::GetCurrentClockPulse() {
    const auto now = steady_clock::now();
    auto now_ms = time_point_cast<milliseconds>(now).time_since_epoch();
    auto durationSinceStart = (now_ms - absoluteStartTime_ms).count();
    return(static_cast<int>(durationSinceStart) / millisecondsPerPulse);
}
