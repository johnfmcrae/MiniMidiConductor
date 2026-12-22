//
// Created by John McRae on 2026-12-20.
//
#include "./headers/MidiSequenceHandler.h"
#include <chrono>
#include <ctime>

using namespace std::chrono;

MidiClock::MidiClock(float BPM) : ClockBPM(BPM) {
    millisecondsPerPulse = MILLISECONDS_PER_MINUTE / (BPM * PULSE_PER_QUARTER_NOTE);
    StartClock();
}

void MidiClock::SetBPM(float BPM) {
    ClockBPM = BPM;
}

void MidiClock::StartClock() {
    const auto now = steady_clock::now();
    absoluteStartTime_ms = time_point_cast<milliseconds>(now).time_since_epoch();
    currentClockPulse = GetCurrentClockPulse();
}

int MidiClock::GetCurrentClockPulse() {
    const auto now = steady_clock::now();
    auto now_ms = time_point_cast<milliseconds>(now).time_since_epoch();
    auto durationSinceStart = (now_ms - absoluteStartTime_ms).count();
    return(static_cast<int>(durationSinceStart) / millisecondsPerPulse);
}

int MidiClock::GetNextClockPulse() {
    int nextClockPulse = GetCurrentClockPulse();
    while (nextClockPulse <= currentClockPulse) {
        nextClockPulse = GetCurrentClockPulse();
    }
    currentClockPulse = nextClockPulse;
    return currentClockPulse;
}

int MidiClock::WaitForNextClockPulse() {
    std::this_thread::sleep_for(milliseconds(static_cast<long>(millisecondsPerPulse)));
    currentClockPulse = GetCurrentClockPulse();
    return currentClockPulse;
}

SequencePlaybackHandler::SequencePlaybackHandler() {
    midiClock = new MidiClock(120);
    playbackDevice.ConnectToDefaultPort();
}

void SequencePlaybackHandler::SetBPM(float BPM) {
    midiClock->SetBPM(BPM);
}

void SequencePlaybackHandler::PlayCurrentSequence(std::vector<MidiEvent> midiPlaybackEvents) {
    if (midiPlaybackEvents.empty())
        return;

    midiClock->StartClock();
    int currentClockPulse = 0;

    for (auto currentEvent : midiPlaybackEvents) {
        while (currentEvent.pulse > currentClockPulse) {
            currentClockPulse = midiClock->WaitForNextClockPulse();
        }
        playbackDevice.sendMessage(currentEvent.noteBytes);
    }
}
