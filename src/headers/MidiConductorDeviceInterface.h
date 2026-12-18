//
// Created by John McRae on 2026-12-17.
//

#ifndef MINIMIDICONDUCTOR_MIDICONDUCTORDEVICEINTERFACE_H
#define MINIMIDICONDUCTOR_MIDICONDUCTORDEVICEINTERFACE_H

#endif //MINIMIDICONDUCTOR_MIDICONDUCTORDEVICEINTERFACE_H

#include <libremidi/libremidi.hpp>
#include <iostream>
#include <optional>

#include <string>

class MidiConductorDeviceInterface {
public:
    std::string DeviceName;
    std::string PortName;

private:
    std::size_t deviceID;
    std::optional<libremidi::output_port> libremidiOutputPort;
    std::optional<libremidi::input_port>  libremidiInputPort;

public:
    MidiConductorDeviceInterface();
    void ConnectToDefaultPort();
    std::string GetDeviceName();
    std::string GetPortName();
    // get available devices
    // get available ports
    // set device
    // set port
};