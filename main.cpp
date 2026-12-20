#include "Location.h"
#include "Player.h"
#include "Display.h"
#include "Story.h"
#include <iostream>
#include <string>
#include <cstdlib>   
#include <ctime>    
using namespace std;

// Adds one choice to a location and the place it leads to so the two vectors in Location stay matched up
void Link(Location& from, string choiceText, Location& to) {
    from.AddChoice(choiceText);
    from.AddNextLoc(&to);
}

// code guessing game for the safee in the office
bool PlaySafeGame() {
    int secret = rand() % 900 + 100;      // keeps it in a 3 digit range
    int guessesLeft = 10;                 
    string input;

    cout << "\nYou kneel at the safe and touch the dial. Three digits, "
         << guessesLeft << " tries." << endl;

    while (guessesLeft > 0) {
        cout << "\nCode (" << guessesLeft << " tries left): ";
        getline(cin, input);

        // valid input = exactly three digits (bad input does not count as a try)
        bool valid = (input.size() == 3);
        for (int i = 0; i < input.size(); i++) {
            if (input.at(i) < '0' || input.at(i) > '9') {
                valid = false;
            }
        }
        if (!valid) {
            cout << "Enter exactly three digits." << endl;
            continue;
        }

        int guess = stoi(input); // string to integer function (used with help from Claude)
        if (guess == secret) {
            cout << "\nCLUNK. The safe swings open." << endl;
            return true;
        }

        guessesLeft--;
        if (guess < secret) {
            cout << "The dial scrapes: too low." << endl;
        } else {
            cout << "The dial scrapes: too high." << endl;
        }
    }

    cout << "\nThe dial locks with a shriek. Something upstairs heard that." << endl;
    return false;
}

// Things that happen when the player ARRIVES at a location
// (sanity changes, items, the safe game).
void ApplyArrivalEffects(Player& player, string name) {
    if (name == "reception") {
        if (!player.HasItem("Torn Page")) {
            player.AddToInv("Torn Page");
            cout << "\n[Added to inventory: Torn Page]" << endl;
        }
    } else if (name == "east_hall") {
        player.DecreaseSanity(10);
        cout << "\n[Sanity -10]" << endl;
    } else if (name == "pharmacy") {
        if (!player.HasItem("Pills")) {          // only works once
            player.AddToInv("Pills");
            player.IncreaseSanity(20);
            cout << "\n[Added to inventory: Pills]  [Sanity +20]" << endl;
        }
    } else if (name == "theater") {
        player.DecreaseSanity(25);
        cout << "\n[Sanity -25]" << endl;
    } else if (name == "morgue") {
        player.DecreaseSanity(20);
        cout << "\n[Sanity -20]" << endl;
    } else if (name == "office") {
        if (!player.HasItem("Basement Key")) {
            if (PlaySafeGame()) {
                player.AddToInv("Basement Key");
                cout << "[Added to inventory: Basement Key]" << endl;
            } else {
                player.DecreaseSanity(15);
                cout << "[Sanity -15]" << endl;
            }
        }
    }
}

int main() {
    srand(time(0));    // seed rand() for the safe code

    
    Location gate, foyer, reception, eastHall, westHall, pharmacy;
    Location nursesStation, stairwell, secondFloor, theater, office;
    Location basementDoor, boilerRoom, morgue, cell, ritualRoom;
    Location endingCoward, endingMadness, endingCaught, endingEscape;

    
    gate.SetLocName("gate");
    foyer.SetLocName("foyer");
    reception.SetLocName("reception");
    eastHall.SetLocName("east_hall");
    westHall.SetLocName("west_hall");
    pharmacy.SetLocName("pharmacy");
    nursesStation.SetLocName("nurses_station");
    stairwell.SetLocName("stairwell");
    secondFloor.SetLocName("second_floor");
    theater.SetLocName("theater");
    office.SetLocName("office");
    basementDoor.SetLocName("basement_door");
    boilerRoom.SetLocName("boiler_room");
    morgue.SetLocName("morgue");
    cell.SetLocName("cell");
    ritualRoom.SetLocName("ritual_room");
    endingCoward.SetLocName("ending_coward");
    endingMadness.SetLocName("ending_madness");
    endingCaught.SetLocName("ending_caught");
    endingEscape.SetLocName("ending_escape");

    // use link function to connect choices with locations
    Link(gate, "Slip through the gate", foyer);
    Link(gate, "Get back in your car and drive away", endingCoward);

    Link(foyer, "Search the reception desk", reception);
    Link(foyer, "Take the east hallway", eastHall);
    Link(foyer, "Take the west hallway", westHall);
    Link(foyer, "Try the basement door", basementDoor);

    Link(reception, "Return to the foyer", foyer);

    Link(eastHall, "Enter the pharmacy", pharmacy);
    Link(eastHall, "Retreat to the foyer", foyer);

    Link(westHall, "Enter the nurses' station", nursesStation);
    Link(westHall, "Climb the stairwell", stairwell);
    Link(westHall, "Go back to the foyer", foyer);

    Link(pharmacy, "Return to the east hall", eastHall);

    Link(nursesStation, "Return to the west hall", westHall);

    Link(stairwell, "Go up to the second floor", secondFloor);
    Link(stairwell, "Go back down to the west hall", westHall);

    Link(secondFloor, "Enter the operating theater", theater);
    Link(secondFloor, "Enter the Director's office", office);
    Link(secondFloor, "Go back down the stairs", stairwell);

    Link(theater, "Flee back to the landing", secondFloor);

    Link(office, "Leave the office", secondFloor);

    Link(basementDoor, "Unlock the chains and go down", boilerRoom);
    Link(basementDoor, "Go back to the foyer", foyer);

    Link(boilerRoom, "Enter the morgue", morgue);
    Link(boilerRoom, "Go back to the basement door", basementDoor);

    Link(morgue, "Go through the narrow door", cell);
    Link(morgue, "Go back to the boiler room", boilerRoom);

    Link(cell, "Follow Mara into the ritual room", ritualRoom);
    Link(cell, "Return to the morgue", morgue);

    Link(ritualRoom, "Grab Mara's hand and run", endingEscape);
    Link(ritualRoom, "Step toward the altar", endingCaught);

    

    // player setup
    Player* player = new Player;       // created on the heap with new
    player->SetSanity(70);             // starts below 100 so the pills matter
    player->SetCurrentLoc(&gate);

    ShowTitleScreen();

    // game loop
    while (true) {
        Location* loc = player->GetCurrLoc();
        string name = loc->GetLocName();

        PrintLocation(loc);

        // endings: show the ending screen and stop
        if (IsEnding(name)) {
            PrintEnding(loc, *player);
            break;
        }

        ApplyArrivalEffects(*player, name);

        // sanity gone: jump to the madness ending
        if (player->GetSanity() <= 0) {
            PressEnter();
            player->SetCurrentLoc(&endingMadness);
            continue;
        }

        PrintChoices(loc);

        int choice = AskChoice(loc->GetChoices().size());

        // -2 means the player typed i: show status, then ask again
        while (choice == -2) {
            PrintStatus(*player);
            PrintLocation(loc);
            PrintChoices(loc);
            choice = AskChoice(loc->GetChoices().size());
        }

        // the chained door needs the key
        if (name == "basement_door" && choice == 0 && !player->HasItem("Basement Key")) {
            cout << "\nThe chains do not budge. You need a key." << endl;
            PressEnter();
            continue;
        }

        player->SetCurrentLoc(loc->GetNextLoc(choice));
    }

    delete player;                     // free the heap memory before the program ends
    player = nullptr;

    return 0;
}