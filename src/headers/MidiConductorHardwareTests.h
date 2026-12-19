//
// Created by John McRae on 2026-12-17.
//

#ifndef MINIMIDICONDUCTOR_MIDICONDUCTORHARDWARETESTS_H
#define MINIMIDICONDUCTOR_MIDICONDUCTORHARDWARETESTS_H

#endif //MINIMIDICONDUCTOR_MIDICONDUCTORHARDWARETESTS_H

#include "MidiConductorDeviceInterface.h"
#include <iostream>

void PlayLoopOnDefaultPort() {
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