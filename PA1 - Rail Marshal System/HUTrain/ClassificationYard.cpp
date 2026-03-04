#include "ClassificationYard.h"
#include <iostream>

ClassificationYard::ClassificationYard() {}
ClassificationYard::~ClassificationYard() { clear(); }

WagonList &ClassificationYard::getBlockTrain(int destination, int cargoType)
{
    return blockTrains[destination][cargoType];
}

WagonList *ClassificationYard::getBlocksFor(Destination dest)
{
    return blockTrains[static_cast<int>(dest)];
}

// Inserts vagon to the corract place at the yard
void ClassificationYard::insertWagon(Wagon *w)
{
    if (!w)
        return;
    int dest = static_cast<int>(w->getDestination());
    int cargo = static_cast<int>(w->getCargoType());
    blockTrains[dest][cargo].insertSorted(w);
}

// Merges multiple blocks into a train while keeping blocks grouped
Train *ClassificationYard::assembleTrain(Destination dest, const std::string &trainName)
{
    // TODO: Collect wagons of the same destination and assemble them into a single Train.

    /**
     * - Blocks of the same cargo type must remain grouped together.
     * - These groups must be appended to the train in descending order
     * based on their heaviest wagon.
     * - Hazardous cargo (e.g., OIL) must always be placed at the very end of the train,
     * and only one hazardous block can be included per train.*/

    int destIdx = static_cast<int>(dest);
    Train *newTrain = new Train(trainName, dest);

    WagonList hazarBlock;
    int hazardousIdx = static_cast<int>(CargoType::HAZARDOUS);

    if (!blockTrains[destIdx][hazardousIdx].isEmpty()) {
        hazarBlock = std::move(blockTrains[destIdx][hazardousIdx]);
    }

    for (int x = 0; x < NUM_CARGOTYPES_INT - 1; ++x) {

        bool maxBlockFound = false;
        int maxWeight = 0;
        int maxIdx = 0;

        for (int i = 0; i < NUM_CARGOTYPES_INT; ++i)
        {
            if (i != hazardousIdx && !blockTrains[destIdx][i].isEmpty())
            {
                int currentWeight = blockTrains[destIdx][i].getFront()->getWeight();

                if (!maxBlockFound || currentWeight > maxWeight) {
                    maxWeight = currentWeight;
                    maxIdx = i;
                    maxBlockFound = true;
                }
            }
        }

        if (maxBlockFound) {
            newTrain->appendWagonList(blockTrains[destIdx][maxIdx]);
        } else {
            break;
        }
    }

    if (!hazarBlock.isEmpty()) {
        newTrain->appendWagonList(hazarBlock);
    }


    if (newTrain->getWagons().isEmpty()) {
        delete newTrain;
        return nullptr;
    }

    return newTrain;
}

bool ClassificationYard::isEmpty() const
{
    /** TODO: Check if the entire classification yard is empty.
     *
     * The yard is empty if every blockTrain list for all destination-cargo pairs is empty.
     */
    for (int i = 0; i < NUM_DESTINATIONS_INT; ++i) {
        for (int j = 0; j < NUM_CARGOTYPES_INT; ++j) {
            if (!blockTrains[i][j].isEmpty()) {
                return false;
            }
        }
    }
    return true;
}

void ClassificationYard::clear()
{
    /** TODO: Clear all wagons from the classification yard.
     *
     * Used when resetting or ending the simulation.
     */
    for (int i = 0; i < NUM_DESTINATIONS_INT; ++i) {
        for (int j = 0; j < NUM_CARGOTYPES_INT; ++j) {
            blockTrains[i][j].clear();
        }
    }
}

// Print function is already implemented to keep output uniform
void ClassificationYard::print() const
{
    for (int i = 0; i < static_cast<int>(Destination::NUM_DESTINATIONS); ++i)
    {
        auto dest = destinationToString(static_cast<Destination>(i));
        std::cout << "Destination " << dest << ":\n";
        for (int j = 0; j < static_cast<int>(CargoType::NUM_CARGOTYPES); ++j)
        {
            if (!blockTrains[i][j].isEmpty())
            {
                auto type = cargoTypeToString(static_cast<CargoType>(j));
                std::cout << "  CargoType " << type << ": ";
                blockTrains[i][j].print();
            }
        }
    }
}