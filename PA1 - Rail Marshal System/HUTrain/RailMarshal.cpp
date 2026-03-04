#include "RailMarshal.h"
#include <iostream>
#include <sstream>
#include <algorithm>

RailMarshal::RailMarshal()
{
    // TODO: Initialize each track in the departure yard.
    // Each TrainTrack corresponds to one Destination.
}

RailMarshal::~RailMarshal()
{
    // TODO: Cleanup remaining trains, prevent memory leaks
}

// Getter (ready)
ClassificationYard &RailMarshal::getClassificationYard()
{
    return classificationYard;
}

// Getter (ready)
TrainTrack &RailMarshal::getDepartureYard(Destination dest)
{
    int idy = static_cast<int>(dest);
    return departureYard[idy];
}

void RailMarshal::processCommand(const std::string &line)
{
    // TODO: Parse user commands from input lines.
    // if ADD_WAGON
    // Use: std::cout << "Error: Invalid ADD_WAGON parameters.\n";
    // Use: std::cout << "Wagon " << *w << " added to yard." << std::endl;

    // if REMOVE_WAGON
    // Use: std::cout << "Error: Invalid REMOVE_WAGON parameters.\n";
    // Use: std::cout << "Wagon " << id << " removed." << std::endl;
    // Use: std::cout << "Error: Wagon " << id << " not found." << std::endl;

    // if ASSEMBLE_TRAIN
    //  Use: std::cout << "Error: Invalid ASSEMBLE_TRAIN parameters.\n";
    //  Use: std::cout << "No wagons to assemble for " << destStr << std::endl;
    //  verify couplers and possibly split (deterministic)
    //  Keep splitting the *front* train until no more overloaded couplers found
    //  create new train with same destination and name suffix
    //  use std::cout << "Train " << newTrain->getName() << " assembled after split with "
    //  << newTrain->getWagons()<< " wagons." << std::endl;
    // use std::cout << "Train " << t->getName() << " assembled with " << t->getWagons() << " wagons." << std::endl;

    // if DISPATCH_TRAIN
    //  use: std::cout << "Error: Invalid DISPATCH parameters.\n";
    //  use: std::cout << "Error: No trains to dispatch from track " << destStr << ".\n";
    //  use:  std::cout << "Dispatching " << train->getName() << " (" << t->getTotalWeight() << " tons)." << std::endl;

    // if PRINT_YARD
    //  use std::cout << "--- classification Yard ---\n";

    // if PRINT_TRACK
    //  use std::cout << "Error: Invalid PRINT_TRACK parameters.\n";

    // if AUTO_DISPATCH <ON/OFF>
    // Enable or disable automatic dispatch when weight exceeds limits.
    // std::cout << "Error: Invalid AUTO_DISPATCH parameters.\n";
    // print "Auto dispatch "enabled" / "disabled"

    // if CLEAR
    // Completely reset the system (yard + departure tracks).
    // std::cout << "System cleared." << std::endl;

    // else std::cout << "Error: Unknown command '" << cmd << "'" << std::endl;
    std::stringstream ss(line);
    std::string cmd;
    ss >> cmd;

    if (cmd == "ADD_WAGON")
    {
        int id, weight, maxLoad;
        std::string cargoStr, destStr;

        if (ss >> id >> cargoStr >> destStr >> weight >> maxLoad) {
            CargoType cargo = parseCargo(cargoStr);
            Destination dest = parseDestination(destStr);

            Wagon* w = new Wagon(id, cargo, dest, weight, maxLoad);
            classificationYard.insertWagon(w);
            std::cout << "Wagon " << *w << " added to yard." << std::endl;
        } else {
            std::cout << "Error: Invalid ADD_WAGON parameters.\n";
        }
    }
    else if (cmd == "REMOVE_WAGON")
    {
        int id;
        if (ss >> id) {
            Wagon* removedWagon = nullptr;

            for (int i = 0; i < NUM_DESTINATIONS_INT; ++i) {
                for (int j = 0; j < NUM_CARGOTYPES_INT; ++j) {
                    removedWagon = classificationYard.getBlockTrain(i, j).detachById(id);
                    if (removedWagon != nullptr) break;
                }
                if (removedWagon != nullptr) break;
            }

            if (removedWagon != nullptr) {
                std::cout << "Wagon " << id << " removed." << std::endl;
                delete removedWagon;
            } else {
                std::cout << "Error: Wagon " << id << " not found." << std::endl;
            }
        } else {
            std::cout << "Error: Invalid REMOVE_WAGON parameters.\n";
        }
    }
    else if (cmd == "ASSEMBLE_TRAIN")
    {
        std::string destStr;
        if (ss >> destStr) {
            Destination dest = parseDestination(destStr);
            TrainTrack& track = getDepartureYard(dest);


            std::string trainName = track.generateTrainName();
            Train* newTrain = classificationYard.assembleTrain(dest, trainName);

            if (newTrain == nullptr) {
                std::cout << "No wagons to assemble for " << destStr << std::endl;
            } else {
                std::cout << "Train " << newTrain->getName() << " assembled with " << newTrain->getWagons() << " wagons." << std::endl;


                int splitCounter = 1;
                while (true) {
                    Train* splitTrain = newTrain->verifyCouplersAndSplit(splitCounter);
                    if (splitTrain == nullptr) {

                        track.addTrain(newTrain);
                        break;
                    }
                    else
                        {
                        std::cout << "Train " << splitTrain->getName() << " assembled after split with "
                                  << splitTrain->getWagons()<< " wagons." << std::endl;

                        track.addTrain(splitTrain);
                        splitCounter++;
                    }
                }
            }
        } else {
             std::cout << "Error: Invalid ASSEMBLE_TRAIN parameters.\n";
        }
    }
    else if (cmd == "DISPATCH_TRAIN")
    {
         std::string destStr;
         if (ss >> destStr) {
            Destination dest = parseDestination(destStr);
            dispatchFromTrack(dest);
         } else {
            std::cout << "Error: Invalid DISPATCH parameters.\n";
         }
    }
    else if (cmd == "PRINT_YARD")
    {
        std::cout << "--- classification Yard ---\n";
        classificationYard.print();
        std::cout << "--- Departure Yard ---\n";
        printDepartureYard();
    }
    else if (cmd == "PRINT_TRACK")
    {
        std::string destStr;
        if (ss >> destStr) {
            Destination dest = parseDestination(destStr);
            int idy = static_cast<int>(dest);
            std::cout << "Track " << idy << " (" << destinationToString(dest) << "):\n";
            departureYard[idy].printTrack();
        } else {
            std::cout << "Error: Invalid PRINT_TRACK parameters.\n";
        }
    }
    else if (cmd == "AUTO_DISPATCH")
    {
        std::string mode;
        if (ss >> mode) {
            if (mode == "ON") {
                TrainTrack::autoDispatch = true;
                std::cout << "Auto dispatch enabled\n";
            } else if (mode == "OFF") {
                TrainTrack::autoDispatch = false;
                std::cout << "Auto dispatch disabled\n";
            } else {
                std::cout << "Error: Invalid AUTO_DISPATCH parameters.\n";
            }
        } else {
            std::cout << "Error: Invalid AUTO_DISPATCH parameters.\n";
        }
    }
    else if (cmd == "CLEAR")
    {
        classificationYard.clear();


        for (int i = 0; i < NUM_DESTINATIONS_INT; ++i)
        {
            departureYard[i] = TrainTrack(static_cast<Destination>(i));
        }

        std::cout << "System cleared." << std::endl;
    }
    else
    {
        std::cout << "Error: Unknown command '" << cmd << "'" << std::endl;
    }
}

void RailMarshal::dispatchFromTrack(Destination dest)
{
    // TODO: Dispatch the next train (frontmost) from the specified track.
    // std::cout << "Error: No trains to dispatch from Track " << destIndex << ".\n";
    /*std::cout << "Train " << t->getName()
              << " departed from Track " << destIndex
              << " (" << destinationToString(static_cast<Destination>(destIndex)) << ").\n";
     */
    TrainTrack& track = getDepartureYard(dest);

    if (track.isEmpty()) {
        std::cout << "Error: No trains to dispatch from track " << destinationToString(dest) << ".\n";
    } else {
        Train* t = track.departTrain(); //
        std::cout << "Train " << t->getName() << " departed from Track " << destinationToString(dest) << " (" << t->getTotalWeight() << " tons)." << std::endl;

        delete t;
    }
}

void RailMarshal::printDepartureYard() const
{
    for (int i = 0; i < NUM_DESTINATIONS_INT; ++i)
    {
        std::cout << "Track " << i << " ("
                  << destinationToString(static_cast<Destination>(i)) << "):\n";
        departureYard[i].printTrack();
    }
}

// Debug helper functions
void RailMarshal::printStatus() const
{
    std::cout << "--- classification Yard ---\n";
    classificationYard.print();

    std::cout << "--- Departure Yard ---\n";
    for (int i = 0; i < static_cast<int>(Destination::NUM_DESTINATIONS); ++i)
    {
        departureYard[i].printTrack();
    }
}
