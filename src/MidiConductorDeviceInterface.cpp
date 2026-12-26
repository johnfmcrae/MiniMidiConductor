//
// Created by John McRae on 2026-12-17.
//

#include "headers/MidiConductorDeviceInterface.h"
#include <iostream>
#include <memory>

MidiConductorDeviceInterface::MidiConductorDeviceInterface() {
    DeviceName = "NO DEVICE";
    PortName = "NO PORT";
    deviceID = -1;
}

void MidiConductorDeviceInterface::ConnectToDefaultPort() {
    libremidiOutputPort = libremidi::midi1::out_default_port();
    if (!libremidiOutputPort)
        std::cerr << "No default MIDI output port found\n";

    libremidiInputPort  = libremidi::midi1::in_default_port();
    if (!libremidiInputPort)
        std::cerr << "No default MIDI input port found\n";

    DeviceName = libremidiOutputPort->device_name;
    PortName = libremidiInputPort->port_name;
    deviceID = std::hash<std::string>{}(DeviceName + PortName);

    midiOut.open_port(*libremidiOutputPort);
    if (!midiOut.is_port_open()) {
        std::cerr << "Failed to open port\n";
    }
}

std::string MidiConductorDeviceInterface::GetDeviceName() {
    return DeviceName;
}

std::string MidiConductorDeviceInterface::GetPortName() {
    return PortName;
}

void MidiConductorDeviceInterface::sendMessage(std::array<int, 3> noteBytes) {
    midiOut.send_message(noteBytes[0], noteBytes[1], noteBytes[2]);
}

void MidiConductorDeviceInterface::StartNoteListening(std::function<void(std::array<int, 3>)> noteEventCallback) {

}
