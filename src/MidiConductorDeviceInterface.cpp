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
    auto defaultMidiInCallback = [](const libremidi::message& message) {
        throw std::runtime_error("MIDI in callback not assigned");
    };
    midiIn.emplace(libremidi::input_configuration{ .on_message = defaultMidiInCallback });
}

MidiConductorDeviceInterface::~MidiConductorDeviceInterface() {
    midiIn.reset();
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

void MidiConductorDeviceInterface::StartNoteListening(const std::function<void(std::array<int, 3>)>& noteEventCallback) {
    auto noteEventAdapterCallback = [noteEventCallback](const libremidi::message& message) {
        auto messageType = message.get_message_type();
        if ((messageType == libremidi::message_type::NOTE_ON) || messageType == libremidi::message_type::NOTE_OFF) {
            if (message.size() != 3)
                return;
            auto statusByte   = static_cast<int>(message.bytes[0]);
            auto noteByte     = static_cast<int>(message.bytes[1]);
            auto velocityByte = static_cast<int>(message.bytes[2]);
            std::array<int, 3> byteArray = {statusByte, noteByte, velocityByte};
            // need to mutex this callback I think
            noteEventCallback(byteArray);
        }
    };
    midiIn.emplace(libremidi::input_configuration{ .on_message = noteEventAdapterCallback });
    midiIn->open_port(*libremidiInputPort);
}

void MidiConductorDeviceInterface::StopNoteListening() {
    if (midiIn.has_value())
        midiIn->close_port();
}
