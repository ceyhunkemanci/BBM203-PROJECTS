#include "Team.h"

#include <iostream>

Team::Team()
    : teamID(-1),
      maxLoadCapacity(0),
      currentWorkload(0),
      missionStack(4) {
}

Team::Team(int id, int maxLoad)
    : teamID(id),
      maxLoadCapacity(maxLoad),
      currentWorkload(0),
      missionStack(4) {
}

int Team::getId() const {
    return teamID;
}

int Team::getMaxLoadCapacity() const {
    return maxLoadCapacity;
}

int Team::getCurrentWorkload() const {
    return currentWorkload;
}

void Team::setId(int id) {
    teamID = id;
}

void Team::setMaxLoadCapacity(int maxLoad) {
    maxLoadCapacity = maxLoad;
}

bool Team::hasActiveMission() const {
    return !missionStack.isEmpty();
}

bool Team::tryAssignRequest(const Request& req) {
    //Implement tryAssignRequest function as explained in the PDF.
    if (req.computeWorkloadContribution() + currentWorkload > maxLoadCapacity) {
        return false;
    }
    missionStack.push(req);
    currentWorkload += req.computeWorkloadContribution();
    return true;
}

void Team::rollbackMission(RequestQueue& supplyQueue, RequestQueue& rescueQueue) {
    //Implement rollbackMission function as explained in the PDF.
    Request req;
    Request* temp_array = new Request[missionStack.size()];
    int size = missionStack.size();
    for (int i = 0; i < size; i++) {
        missionStack.pop(req);
        temp_array[i] = req;
    }

    for (int i = size - 1; i >= 0; i--) {
        req = temp_array[i];
        if (req.getType() == "SUPPLY") {
            supplyQueue.enqueue(req);
        }
        else if (req.getType() == "RESCUE") {
            rescueQueue.enqueue(req);
        }
    }
    delete [] temp_array;
    currentWorkload = 0;
}

void Team::clearMission() {
    missionStack.clear();
    currentWorkload = 0;
}

const MissionStack& Team::getMissionStack() const {
    return missionStack;
}
