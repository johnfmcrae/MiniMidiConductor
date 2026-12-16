//
// Created by John McRae on 2026-12-15.
//
#include <array>

struct MidiEvent {
    int tick;
    std::array<int, 3> noteBytes;
};