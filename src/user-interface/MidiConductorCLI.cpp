//
// Created by John McRae on 2026-12-15.
//
#include <iostream>
#include <string>
#include "MidiConductorCLI.h"
#include "../libremidi-tests/mainMenu.hpp"
#include "../headers/MidiConductorHardwareTests.h"

using namespace std;

void MidiConductorCLI() {
    string userInput;
    while (!(userInput == "x" || userInput == "X")) {
        MidiConductorCLIMainPage();
        cin >> userInput;
        cout << endl;
        if (userInput == "x" || userInput == "X")
            break;
        try
        {
            switch (stoi(userInput))
            {
                case 1:
                    MidiConductorCLITests();
                    break;
                case 2:
                    mainMenu();
                    break;
                default:
                    break;
            }
        }
        catch (std::invalid_argument const &ex) {
            std::cout << "Invalid input:" << ex.what() << endl;
        }
    }
}

void MidiConductorCLITests() {
    string userInput;
    while (!(userInput == "x" || userInput == "X")) {
        MidiConductorTestsMenu();
        cin >> userInput;
        cout << endl;
        if (userInput == "x" || userInput == "X")
            break;
        try
        {
            switch (stoi(userInput))
            {
                case 1:
                    TestDeviceInterfaceOnDefaultPort();
                    break;
                case 2:
                    TestSequenceHandlerWithConstantLoop();
                    break;
                default:
                    break;
            }
        }
        catch (std::invalid_argument const &ex) {
            std::cout << "Invalid input:" << ex.what() << endl;
        }
    }
}

void MidiConductorCLIMainPage() {
    cout << "-- Main Menu --\n";
    cout << "1. Run MiniMidiConductor\n";
    cout << "2. Run libremidi tests\n";
    cout << endl;
    cout << "[x] exit\n";
    cout << endl;
}

void MidiConductorTestsMenu() {
    cout << "-- Main Menu --\n";
    cout << "1. Run TestDeviceInterfaceOnDefaultPort\n";
    cout << "2. Run TestSequenceHandlerWithConstantLoop\n";
    cout << endl;
    cout << "[x] exit\n";
    cout << endl;
}