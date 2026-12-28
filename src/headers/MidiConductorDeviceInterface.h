//
// Created by John McRae on 2026-12-17.
//

#pragma once

#include "../structs/MidiEvent.h"
#include <libremidi/libremidi.hpp>
#include <optional>
#include <string>
#include <functional>

class MidiConductorDeviceInterface {
public:
    std::string DeviceName;
    std::string PortName;

private:
    std::size_t deviceID;
    std::optional<libremidi::output_port> libremidiOutputPort;
    std::optional<libremidi::input_port>  libremidiInputPort;
    libremidi::midi_out midiOut;
    std::optional<libremidi::midi_in> midiIn;

public:
    MidiConductorDeviceInterface();
    ~MidiConductorDeviceInterface();
    void ConnectToDefaultPort();
    std::string GetDeviceName();
    std::string GetPortName();
    void sendMessage(std::array<int, 3> noteBytes);
    void StartNoteListening(const std::function<void(std::array<int, 3>)>& noteEventCallback);
    void StopNoteListening();
    // get available devices
    // get available ports
    // set device
    // set port
};