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
                case 3:
                    RecordingToConsolePrintTest();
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
    cout << "-- MidiConductor Test Menu --\n";
    cout << "1. Run TestDeviceInterfaceOnDefaultPort\n";
    cout << "2. Run TestSequenceHandlerWithConstantLoop\n";
    cout << "3. Run recording to console print test\n";
    cout << endl;
    cout << "[x] exit\n";
    cout << endl;
}

void RecordingToConsolePrintTest() {
    TestRecordingHandler testRecordingHandler;
    string userInput;
    cout << "-- Record Notes and Print in Console --\n";
    cout << "Start recording with [r], exit test with [x]\n";
    while (!(userInput == "x" || userInput == "X")) {
        cin >> userInput;
        cout << endl;
        if (userInput == "x" || userInput == "X")
            break;
        try
        {
            if (userInput == "r" || userInput == "R") {
                testRecordingHandler.TestStartRecording();
                cout << "Recording started, stop recording with [s]\n";
                cin >> userInput;
                cout << endl;
                if (userInput == "s" || userInput == "S") {
                    testRecordingHandler.TestStopRecording();
                    cout << "Recording stopped, events recorded:\n";
                    cout << testRecordingHandler.GetprintableMidiEvents();
                }
            }
        }
        catch (std::invalid_argument const &ex) {
            std::cout << "Invalid input:" << ex.what() << endl;
        }
    }
}