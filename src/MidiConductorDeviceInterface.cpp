//
// Created by John McRae on 2026-12-17.
//

#include "headers/MidiConductorDeviceInterface.h"

MidiConductorDeviceInterface::MidiConductorDeviceInterface() {
    DeviceName = "NO DEVICE";
    PortName = "NO PORT";
    deviceID = -1;
}

void MidiConductorDeviceInterface::ConnectToDefaultPort() {
    libremidiOutputPort = libremidi::midi1::out_default_port();
    if (!libremidiOutputPort)
        std::cout << "No default MIDI output port found\n";

    libremidiInputPort  = libremidi::midi1::in_default_port();
    if (!libremidiInputPort)
        std::cout << "No default MIDI input port found\n";

    DeviceName = libremidiOutputPort->device_name;
    PortName = libremidiInputPort->port_name;
    deviceID = std::hash<std::string>{}(DeviceName + PortName);
}

std::string MidiConductorDeviceInterface::GetDeviceName() {
    return DeviceName;
}

std::string MidiConductorDeviceInterface::GetPortName() {
    return PortName;
}
