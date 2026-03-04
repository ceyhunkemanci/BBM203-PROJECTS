#include "QuakeAssistController.h"
#include <iostream>
#include <sstream>

QuakeAssistController::QuakeAssistController()
    : teams(nullptr),
      teamCount(0),
      supplyQueue(4),
      rescueQueue(4) {
}

QuakeAssistController::~QuakeAssistController() {
    delete[] teams;
}

bool QuakeAssistController::parseAndExecute(const std::string& line) {
    //Read the input file line by line and execute realtime.
    std::istringstream iss(line);
    std::string command;

    if (!(iss >> command)) {
        return false;
    }

    if (command == "INIT_TEAMS") {
        int numTeams;
        iss >> numTeams;
        initializeTeams(numTeams);
        std::cout << "Initialized " << numTeams << " teams." << std::endl;
        return true;
    }
    if (command == "SET_TEAM_CAPACITY") {
        int teamId, capacity;
        iss >> teamId >> capacity;
        handleSetTeamCapacity(teamId,capacity);
        return true;
    }
    if (command == "ADD_SUPPLY") {

        std::string id, city, type;
        int amount, level;
        iss >> id >> city >> type >> amount >> level;
        handleAddSupply(id,city,type,amount,level);

        return true;
    }
    if (command == "ADD_RESCUE") {

        std::string id, city, risk;
        int numPeople, level;
        iss >> id >> city >> numPeople >> risk >> level;
        handleAddRescue(id,city,numPeople,risk,level);

        return true;
    }
    if (command == "HANDLE_EMERGENCY") {
        int teamID, k;
        iss >> teamID >> k;
        handleHandleEmergency(teamID,k);
        return true;
    }
    if (command == "DISPATCH_TEAM") {
        int teamID;
        iss >> teamID;
        handleDispatchTeam(teamID);
        return true;
    }
    if (command == "PRINT_QUEUES") {
        printQueues();
        return true;
    }
    if (command == "PRINT_TEAM") {
        int teamID;
        iss >> teamID;
        printTeam(teamID);
        return true;
    }
    if (command == "REMOVE_REQUEST") {
        std::string id;
        iss >> id;
        handleRemoveRequest(id);
        return true;
    }
    if (command == "CLEAR") {
        clear();
        return true;
    }
    std::cout << "Unknown command '" << command << "'." << std::endl;
    return false;
}

bool QuakeAssistController::initializeTeams(int numTeams) {
    //Create a team array and initialize it with teams.
    if (teams != nullptr) {
        delete[] teams;
        teams = nullptr;
    }
    teamCount = numTeams;
    teams = new Team[teamCount];
    for (int i = 0; i < teamCount; i++) {
        teams[i].setId(i) ;
    }
    return true;
}

int QuakeAssistController::findTeamIndexById(int teamId) const {
    //Find the index of the team using teamId.
    int idx = -1;
    for (int i = 0; i < teamCount; i++) {
        if (teams[i].getId() == teamId) {
            idx = i;
        }
    }
    return idx;
}

bool QuakeAssistController::handleSetTeamCapacity(int teamId, int capacity) {
    //Find the index of team in the array, update the capacity value of the team.
    int idx = findTeamIndexById(teamId);
    if (idx == -1) {
        std::cout << "Error: Team " << teamId << " not found." << std::endl;
        return false;
    }
    Team& t = teams[idx];
    t.setMaxLoadCapacity(capacity);
    std::cout << "Team " << teamId << " capacity set to "<< capacity << "." << std::endl;
    return true;
}

bool QuakeAssistController::handleAddSupply(const std::string& id,
                                            const std::string& cityStr,
                                            const std::string& supplyTypeStr,
                                            int amount,
                                            int emergencyLevel) {
    //Create new supply request, and add it to the SUPPLY queue.
    Request req(id, cityStr, supplyTypeStr, amount, emergencyLevel);
    supplyQueue.enqueue(req);
    std::cout << "Request "<< id <<" added to SUPPLY queue." << std::endl;
    return true;
}

bool QuakeAssistController::handleAddRescue(const std::string& id,
                                            const std::string& cityStr,
                                            int numPeople,
                                            const std::string& riskStr,
                                            int emergencyLevel) {
    //Create new rescue request, and add it to the RESCUE queue.
    Request req(id,cityStr,numPeople,riskStr,emergencyLevel);
    rescueQueue.enqueue(req);
    std::cout << "Request "<< id <<" added to RESCUE queue." << std::endl;
    return true;
}

bool QuakeAssistController::handleRemoveRequest(const std::string& id) {
    //Remove request using request ID from request(SUPPLY, RESCUE) queue.
    if (id[0] == 'S') {
        if (supplyQueue.removeById(id) == false) {
            std::cout << "Error: Request " << id << " not found." << std::endl;
            return false;
        }
        std::cout << "Request " << id << " removed from queues." << std::endl;
        return true;
    }
    if (id[0] == 'R') {
        if (rescueQueue.removeById(id) == false) {
            std::cout << "Error: Request " << id << " not found." << std::endl;
            return false;
        }
        std::cout << "Request " << id << " removed from queues." << std::endl;
        return true;
    }
    std::cout << "Error: Request " << id << " not found." << std::endl;
    return false;

}

bool QuakeAssistController::handleHandleEmergency(int teamId, int k) {
    // TODO: Implement:
    // 1) Find team by id.
    // 2) For up to k steps:
    //    - Look at front of supplyQueue and rescueQueue using peek().
    //    - Use Request::computeEmergencyScore() to decide which to take.
    //    - If both empty -> break.
    //    - Try teams[teamIdx].tryAssignRequest(chosenRequest).
    //       * If this returns false, print overload message and
    //         call teams[teamIdx].rollbackMission(supplyQueue, rescueQueue),
    //         then break.
    //       * Else, dequeue chosen request from its queue and continue.
    (void)teamId;
    (void)k;
    int idx = findTeamIndexById(teamId);
    Team& t = teams[idx];
    Request frontSupply;
    Request frontRescue;
    int supplyCount = 0;
    int rescueCount = 0;
    for (int i = 0; i < k; i++) {

        bool hasSupply = supplyQueue.peek(frontSupply);
        bool hasRescue = rescueQueue.peek(frontRescue);

        if (!hasSupply && !hasRescue) break;
        bool pickRescue = false;


        if (hasSupply && hasRescue) {

            if (frontRescue.computeEmergencyScore() >= frontSupply.computeEmergencyScore()) {
                pickRescue = true;
            } else {
                pickRescue = false;
            }
        } else if (hasRescue) {
            pickRescue = true;
        } else {
            pickRescue = false;
        }
        Request chosenReq;
        if (pickRescue) {
            rescueQueue.dequeue(chosenReq);
            if (!t.tryAssignRequest(chosenReq)) {
                t.rollbackMission(supplyQueue, rescueQueue);
                if (chosenReq.getType() == "SUPPLY") supplyQueue.enqueue(chosenReq);
                else rescueQueue.enqueue(chosenReq);
                std::cout << "Overload on Team " << teamId << ": rolling back mission." << std::endl;
                return false;
            }
            rescueCount++;
        }
        else {
            supplyQueue.dequeue(chosenReq);
            if (!t.tryAssignRequest(chosenReq)) {
                t.rollbackMission(supplyQueue, rescueQueue);

                if (chosenReq.getType() == "SUPPLY") supplyQueue.enqueue(chosenReq);
                else rescueQueue.enqueue(chosenReq);

                std::cout << "Overload on Team " << teamId << ": rolling back mission." << std::endl;
                return false;
            }
            supplyCount++;
        }
    }
    std::cout << "Team " << teamId << " assigned " << k << " requests (" << supplyCount <<" SUPPLY, " << rescueCount << " RESCUE), total workload " << t.getCurrentWorkload() << "." << std::endl;
    return true;
}

bool QuakeAssistController::handleDispatchTeam(int teamId) {
    int idx = findTeamIndexById(teamId);
    if (idx == -1) {
        std::cout << "Error: Team " << teamId << " not found." << std::endl;
        return true;
    }
    Team& t = teams[idx];
    if (!t.hasActiveMission()) {
        std::cout << "Error: Team " << teamId << " has no active mission." << std::endl;
        return false;
    }
    int workload = t.getCurrentWorkload();
    std::cout << "Team " << teamId << " dispatched with workload " << workload << "." << std::endl;
    t.clearMission();
    return true;
}

void QuakeAssistController::printQueues() const {
    //Print queues.
    std::cout << "SUPPLY QUEUE:" << std::endl;
    int curr = supplyQueue.getFrontIndex();
    for (int i = 0; i < supplyQueue.getCount(); i++) {
        std::cout << supplyQueue.getData()[curr].getId() << " " << supplyQueue.getData()[curr].getCity() << " " <<
        supplyQueue.getData()[curr].getSupplyType() << " " << supplyQueue.getData()[curr].getAmount() << " " <<
        supplyQueue.getData()[curr].getEmergencyLevel() << std::endl;
        curr = (curr + 1) % supplyQueue.getCapacity();
    }

    std::cout << "RESCUE QUEUE:" << std::endl;
    curr = rescueQueue.getFrontIndex();
    for (int i = 0; i < rescueQueue.getCount(); i++) {
        std::cout << rescueQueue.getData()[curr].getId() << " " << rescueQueue.getData()[curr].getCity() << " " <<
            rescueQueue.getData()[curr].getNumPeople() << " " << rescueQueue.getData()[curr].getRisk() << " " <<
                rescueQueue.getData()[curr].getEmergencyLevel() << std::endl;

        curr = (curr + 1) % rescueQueue.getCapacity();
    }

}

void QuakeAssistController::printTeam(int teamId) const {
    //Print team data using teamId.
    int idx = findTeamIndexById(teamId);
    Team& t = teams[idx];
    std::cout << "TEAM "<< t.getId() <<" STACK:" << std::endl;
    for (int i = t.getMissionStack().size() - 1; i >= 0; i--) {
        Request curr = t.getMissionStack().getData()[i];
        if (curr.getType() == "RESCUE") {
            std::cout << curr.getId() << " " << curr.getCity() << " " << curr.getNumPeople() << " " << curr.getRisk()<< " " <<curr.getEmergencyLevel() << std::endl;
        }
        if (curr.getType() == "SUPPLY") {
            std::cout << curr.getId() << " " << curr.getCity() << " " <<
                curr.getSupplyType() << " " << curr.getAmount() << " " <<
                    curr.getEmergencyLevel() << std::endl;
        }
    }
}

void QuakeAssistController::clear() {
    //Clear data.
    supplyQueue.clear();
    rescueQueue.clear();

    if (teams != nullptr) {
        for (int i = 0; i < teamCount; i++) {
            teams[i].clearMission();
        }
    }
    std::cout << "System cleared." << std::endl;
}