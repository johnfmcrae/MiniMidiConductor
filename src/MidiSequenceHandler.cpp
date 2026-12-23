//
// Created by John McRae on 2026-12-20.
//
#include "./headers/MidiSequenceHandler.h"
#include <chrono>
#include <ctime>

using namespace std::chrono;
using namespace std::chrono_literals;

MidiClock::MidiClock(float BPM) : ClockBPM(BPM) {
    millisecondsPerPulse = 1min / (BPM * PULSE_PER_QUARTER_NOTE);
    StartClock();
}

void MidiClock::SetBPM(float BPM) {
    ClockBPM = BPM;
    millisecondsPerPulse = 1min / (BPM * PULSE_PER_QUARTER_NOTE);
}

void MidiClock::StartClock() {
    absoluteStartTime = steady_clock::now();
    currentClockPulse = 0;
}

int MidiClock::GetCurrentClockPulse() const {
    return currentClockPulse;
}

void MidiClock::WaitForNextClockPulse() {
    currentClockPulse++;
    auto waitTimePoint = absoluteStartTime + (millisecondsPerPulse * currentClockPulse);
    std::this_thread::sleep_until(waitTimePoint);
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
    int currentSequencerClockPulse = 0;

    for (auto currentEvent : midiPlaybackEvents) {
        while (currentEvent.pulse > currentSequencerClockPulse) {
            midiClock->WaitForNextClockPulse();
            currentSequencerClockPulse = midiClock->GetCurrentClockPulse();
        }
        playbackDevice.sendMessage(currentEvent.noteBytes);
    }
}
