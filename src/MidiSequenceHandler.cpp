//
// Created by John McRae on 2026-12-20.
//
#include "./headers/MidiSequenceHandler.h"
#include <chrono>

using namespace std::chrono;
using namespace std::chrono_literals;

MidiClock::MidiClock() : ClockBPM() {
    ClockBPM = 120;
    millisecondsPerPulse = 1min / (ClockBPM * static_cast<float>((PULSE_PER_QUARTER_NOTE)));
    StartClock();
}

void MidiClock::SetBPM(float BPM) {
    ClockBPM = BPM;
    millisecondsPerPulse = 1min / (BPM * static_cast<float>((PULSE_PER_QUARTER_NOTE)));
}

void MidiClock::StartClock() {
    absoluteStartTime = steady_clock::now();
    currentClockPulse = 0;
}

int MidiClock::GetCurrentClockPulse() {
    return currentClockPulse;
}

void MidiClock::WaitForNextClockPulse() {
    currentClockPulse++;
    auto waitTimePoint = absoluteStartTime + (millisecondsPerPulse * currentClockPulse);
    std::this_thread::sleep_until(waitTimePoint);
}

int MidiClock::GetClockPulseSinceStart() {
    auto durationSinceStart = steady_clock::now() - absoluteStartTime;
    return static_cast<int>(durationSinceStart / millisecondsPerPulse);
}

SequencePlaybackHandler::SequencePlaybackHandler() {
    playbackDevice.ConnectToDefaultPort();
}

void SequencePlaybackHandler::SetBPM(float BPM) {
    midiClock.SetBPM(BPM);
}

void SequencePlaybackHandler::PlayCurrentSequence(std::vector<MidiEvent> midiPlaybackEvents) {
    if (midiPlaybackEvents.empty())
        return;

    midiClock.StartClock();
    int currentSequencerClockPulse = 0;

    for (auto currentEvent : midiPlaybackEvents) {
        while (currentEvent.pulse > currentSequencerClockPulse) {
            midiClock.WaitForNextClockPulse();
            currentSequencerClockPulse = midiClock.GetCurrentClockPulse();
        }
        playbackDevice.sendMessage(currentEvent.noteBytes);
    }
}

RecordingHandler::RecordingHandler() {
    playbackDevice.ConnectToDefaultPort();
}

void RecordingHandler::SetBPM(float BPM) {
    midiClock.SetBPM(BPM);
}

void RecordingHandler::StartRecording() {
    midiClock.StartClock();
    auto receiveNoteCallback = [this](std::array<int, 3> noteBytes) {
        ReceiveNoteEvent(noteBytes);
    };
    playbackDevice.StartNoteListening(receiveNoteCallback);
}

void RecordingHandler::StopRecording() {
    playbackDevice.StopNoteListening();
}

void RecordingHandler::ReceiveNoteEvent(const std::array<int, 3> receivedNoteBytes) {
    auto currentClockPulse = midiClock.GetClockPulseSinceStart();
    eventMutex.lock();
    MidiEvent newEvent(currentClockPulse, receivedNoteBytes);
    recordedEvents.push_back(newEvent);
    eventMutex.unlock();
}

std::vector<MidiEvent> RecordingHandler::GetRecordedEvents() {
    return recordedEvents;
}
