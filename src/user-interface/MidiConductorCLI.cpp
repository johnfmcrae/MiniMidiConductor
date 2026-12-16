//
// Created by John McRae on 2026-12-15.
//
#include "MidiConductorCLI.h"
#include "../libremidi-tests/mainMenu.hpp"
#include <iostream>
#include <string>


using namespace std;

void MidiConductorCLI() {

    string userInput;

    while (!(userInput == "x" || userInput == "X")) {
        MidiConductorCLIMainPage();
        cin >> userInput;
        cout << endl;
        try
        {
            switch (stoi(userInput))
            {
                case 1:
                    cout << "Selected MidiConductor\n";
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

void MidiConductorCLIMainPage() {
    cout << "-- Main Menu --\n";
    cout << "1. Run MiniMidiConductor\n";
    cout << "2. Run libremidi tests\n";
    cout << endl;
    cout << "[x] exit\n";
    cout << endl;
}