//
// Created by John McRae on 2026-12-15.
//
#pragma once
#include <array>

struct MidiEvent {
    int pulse;
    std::array<int, 3> noteBytes;
};