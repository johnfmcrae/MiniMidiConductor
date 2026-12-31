//
// Created by John McRae on 2026-12-17.
//
#pragma once

#include "MidiConductorDeviceInterface.h"
#include "MidiSequenceHandler.h"
#include <iostream>
#include <vector>

void TestDeviceInterfaceOnDefaultPort() {
    std::cout << "PlayLoopOnDefaultPort" << std::endl;
    MidiConductorDeviceInterface deviceInterface;
    deviceInterface.ConnectToDefaultPort();

    std::array<int, 3> noteOn  = {0x90, 60, 100};
    std::array<int, 3> noteOff = {0x80, 60, 0};

    for (auto i = 0; i < 8; i++) {
        deviceInterface.sendMessage(noteOn);
        std::this_thread::sleep_for(std::chrono::milliseconds(500));
        deviceInterface.sendMessage(noteOff);
    }
}

void TestSequenceHandlerWithConstantLoop() {
    std::array<int, 3> noteOn = {0x90, 60, 100};
    std::array<int, 3> noteOff = {0x80, 60, 0};
    std::vector<MidiEvent> testEvents;
    testEvents.reserve(16);
    for (auto i = 0; i < 8; i++) {
        testEvents.emplace_back((i * 48), noteOn);
        testEvents.emplace_back(((i + 1) * 48), noteOff);
    }
    SequencePlaybackHandler sequencePlaybackHandler;
    sequencePlaybackHandler.SetBPM(100);
    sequencePlaybackHandler.PlayCurrentSequence(testEvents);
}

class TestMidiSequenceHandler {
private:
    SequencePlaybackHandler sequencePlaybackHandler;
    RecordingHandler recordingHandler;
    float BPM;
public:
    TestMidiSequenceHandler() {
        BPM = 100;
        recordingHandler.SetBPM(BPM);
        sequencePlaybackHandler.SetBPM(BPM);
    }
    void TestStartRecording() {
        recordingHandler.StartRecording();
    }
    void TestStopRecording() {
        recordingHandler.StopRecording();
    }
    void PlayBackRecordedEvents() {
        auto recordedEvents = recordingHandler.GetRecordedEvents();
        if (recordedEvents.empty()) {
            std::cout << "No events recorded";
        }
        sequencePlaybackHandler.PlayCurrentSequence(recordedEvents);
    }
    std::string GetPrintableMidiEvents() {
        std::string printableMidiEvents;
        auto recordedEvents = recordingHandler.GetRecordedEvents();
        if (recordedEvents.empty()) {
            return "No events recorded";
        }
        int eventCount = 0;
        for (auto midiEvent : recordedEvents) {
            // example - Event 0: pulse: 20, control: 0x90, note: 60, velocity: 100
            printableMidiEvents += "Event:  " + to_string(eventCount) + ": ";
            printableMidiEvents += "pulse: " + to_string(midiEvent.pulse) + ", ";
            printableMidiEvents += "control: " + to_string(midiEvent.noteBytes[0]) + ", ";
            printableMidiEvents += "note: " + to_string(midiEvent.noteBytes[1]) + ", ";
            printableMidiEvents += "velocity: " + to_string(midiEvent.noteBytes[2]) + "\n";
            eventCount++;
        }
        return printableMidiEvents;
    }
};


