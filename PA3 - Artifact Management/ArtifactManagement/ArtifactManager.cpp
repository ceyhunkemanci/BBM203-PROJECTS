
#include "ArtifactManager.h"
#include <iostream>
#include <sstream>

ArtifactManager::ArtifactManager()
{
}

ArtifactManager::~ArtifactManager()
{
}

int ArtifactManager::tokenize(const std::string &line, std::string tokens[], int maxTokens) const
{
    std::istringstream iss(line);
    std::string tok;
    int count = 0;
    while (iss >> tok && count < maxTokens)
    {
        tokens[count++] = tok;
    }
    return count;
}

void ArtifactManager::parseAndExecute(const std::string &line)
{
    // TODO: read lines and execuıte each command
    // Print "Error: Unknown command" if command is not known
    size_t first = line.find_first_not_of(" \t\r\n");
    if (first == std::string::npos) return;
    size_t last = line.find_last_not_of(" \t\r\n");
    std::string trimmed = line.substr(first, last - first + 1);

    const int MAXTOKENS = 16;
    std::string tokens[MAXTOKENS];
    int count = tokenize(trimmed, tokens, MAXTOKENS);
    if (count == 0) return;

    const std::string &command = tokens[0];

    if (command == "ADD_ARTIFACT") handleAddArtifact(tokens, count);
    else if (command == "REMOVE_ARTIFACT") handleRemoveArtifact(tokens, count);
    else if (command == "HIRE_RESEARCHER") handleHireResearcher(tokens, count);
    else if (command == "FIRE_RESEARCHER") handleFireResearcher(tokens, count);
    else if (command == "REQUEST") handleRequest(tokens, count);
    else if (command == "RETURN") handleReturn(tokens, count);
    else if (command == "RETURN_ALL") handleReturnAll(tokens, count);
    else if (command == "RESEARCHER_LOAD") handleResearcherLoad(tokens, count);
    else if (command == "MATCH_RARITY") handleMatchRarity(tokens, count);
    else if (command == "PRINT_UNASSIGNED") handlePrintUnassigned(tokens, count);
    else if (command == "PRINT_STATS") handlePrintStats(tokens, count);
    else if (command == "CLEAR") handleClear(tokens, count);
    else
    {
        std::cout << "Error: Unknown command'" << command << "'.\n";
    }
}

// =================== COMMAND HANDLERS ===================

void ArtifactManager::handleAddArtifact(const std::string tokens[], int count)
{
    // Expected: ADD_ARTIFACT <id> <name> <rarity> <value>
    // TODO:
    // 1) Check parameter count.
    // 2) Convert <id>, <rarity>, <value> to integers.
    // 3) Create Artifact and attempt to insert into AVL tree.
    // 4) On success: print "Artifact <id> added."
    // 5) On duplicate: print appropriate error (as in the PDF).
    if (count != 5) return;
    int id = std::stoi(tokens[1]);
    int rarity = std::stoi(tokens[3]);
    int value = std::stoi(tokens[4]);
    const std::string &name = tokens[2];

    Artifact artifact(id, name, rarity, value);

    bool isInserted = artifactTree.insertArtifact(artifact);
    if (isInserted) {
        std::cout << "Artifact " << id << " added.\n";
    } else {
        std::cout << "Error: Artifact " << id << " already exists.\n";
    }
}

void ArtifactManager::handleRemoveArtifact(const std::string tokens[], int count)
{
    // Expected: REMOVE_ARTIFACT <id>
    // TODO:
    // 1) Parse id.
    // 2) Find artifact in AVL; if not found, print error.
    // 3) If artifact is assigned , find researcher and
    //    remove artifact from their list.
    // 4) Remove artifact from AVL; print success or error message.
    if (count != 2) return;
    int id = std::stoi(tokens[1]);
    ArtifactNode *artifact = artifactTree.findArtifact(id);
    if (artifact == nullptr) {
        std::cout << "Error: Artifact " << id << " not found.\n";
    }
    else if (artifact->data.assignedToName != "") {
        ResearcherNode *researcher = researcherTree.findResearcher(artifact->data.assignedToName);
        researcher->data.removeArtifact(id);
    }
    artifactTree.removeArtifact(id);
    std::cout << "Artifact " << id << " removed.\n";
}

void ArtifactManager::handleHireResearcher(const std::string tokens[], int count)
{
    // Expected: HIRE_RESEARCHER <name> <capacity>
    // TODO:
    // 1) Parse name and capacity.
    // 2) Create Researcher and insert into RedBlackTree.
    // 3) On success: "Researcher <name> hired."
    // 4) On duplicate: error message.
    if (count != 3) return;
    const std::string &name = tokens[1];
    int capacity = std::stoi(tokens[2]);
    Researcher researcher(name, capacity);
    if (researcherTree.findResearcher(name) != nullptr) {
        std::cout << "Error: Researcher " << name << " already exists.\n";
        return;
    }
    researcherTree.insertResearcher(researcher);
    std::cout << "Researcher " << name << " hired.\n";


}

void ArtifactManager::handleFireResearcher(const std::string tokens[], int count)
{
    // Expected: FIRE_RESEARCHER <name>
    // TODO:
    // 1) Find researcher by name. If not found, print error.
    // 2) For each artifact ID in their assignment list:
    //      - clear assignedToName in AVL.
    // 3) Remove researcher from RBT.
    // 4) Print success message.
    if (count != 2) return;
    const std::string &name = tokens[1];
    ResearcherNode *researcher = researcherTree.findResearcher(name);
    if (researcher == nullptr) {
        std::cout << "Error: Researcher " << name << " not found.\n";
        return;
    }
    for (int i; i < researcher->data.numAssigned; i++){
        int artifactID = researcher->data.assignedArtifacts[i];
        artifactTree.clearAssignedTo(artifactID);
        }

    researcher->data.removeAllArtifacts();
    researcherTree.removeResearcher(name);
    std::cout << "Researcher " << name << " fired.\n";
}

void ArtifactManager::handleRequest(const std::string tokens[], int count)
{
    // Expected: REQUEST <researcherName> <artifactID>
    // TODO:
    // 1) Find researcher by name; error if missing.
    // 2) Find artifact by ID; error if missing.
    // 3) Check artifact is unassigned; error if already assigned.
    // 4) Check researcher capacity; error if at full capacity.
    // 5) On success: add artifact to researcher list AND set assignedToName in AVL.
    //    Print "Artifact <id> assigned to <name>."
    if (count != 3) return;
    const std::string &name = tokens[1];
    int id = std::stoi(tokens[2]);
    ResearcherNode *researcher = researcherTree.findResearcher(name);
    if (researcher == nullptr) {
        std::cout << "Error: Researcher " << name << " not found.\n";
        return;
    }
    ArtifactNode *artifact = artifactTree.findArtifact(id);
    if (artifact == nullptr) {
        std::cout << "Error: Artifact " << id << " not found.\n";
        return;
    }
    if (artifact->data.assignedToName != "") {
        std::cout << "Error: Researcher " << name << " already assigned.\n";
        return;
    }
    if (researcher->data.numAssigned == researcher->data.capacity) {
        std::cout << "Error: Researcher " << name << " 's capacity is full.\n";
        return;
    }
    researcher->data.addArtifact(id);
    artifactTree.setAssignedTo(id, name);
    std::cout << "Researcher " << id << " assigned to " << name << ".\n";


}

void ArtifactManager::handleReturn(const std::string tokens[], int count)
{
    // Expected: RETURN <researcherName> <artifactID>
    // TODO:
    // 1) Validate existence of researcher and artifact.
    // 2) Check that artifact.assignedToName == researcherName.
    // 3) If not, print error.
    // 4) Otherwise, remove artifact from researcher list, clear assignedToName in AVL.
    //    Print "Artifact <id> returned by <name>."
    if (count != 3) return;
    const std::string &name = tokens[1];
    int id = std::stoi(tokens[2]);
    ResearcherNode *researcher = researcherTree.findResearcher(name);
    if (researcher == nullptr) {
        std::cout << "Error: Researcher " << name << " not found.\n";
        return;
    }
    ArtifactNode *artifact = artifactTree.findArtifact(id);
    if (artifact == nullptr) {
        std::cout << "Error: Artifact " << id << " not found.\n";
        return;
    }
    if (artifact->data.assignedToName == name) {
        researcher->data.removeArtifact(id);
        artifactTree.clearAssignedTo(id);
        std::cout << "Artifact " << id << " returned by "<< name <<".\n";
    }
    else {
        std::cout << "Error: Artifact assigned to another researcher.\n";
    }

}

void ArtifactManager::handleReturnAll(const std::string tokens[], int count)
{
    // Expected: RETURN_ALL <researcherName>
    // TODO:
    // 1) Find researcher; error if missing.
    // 2) For each artifact they supervise, clear assignedToName in AVL.
    // 3) Clear researcher's assignment list (removeAllArtifacts()).
    // 4) Print appropriate confirmation message.
    if (count != 2) return;
    const std::string &name = tokens[1];
    ResearcherNode *researcher = researcherTree.findResearcher(name);
    if (researcher == nullptr) {
        std::cout << "Error: Researcher " << name << " not found.\n";
    }
    for (int i; i < researcher->data.numAssigned; i++) {
        int artifactID = researcher->data.assignedArtifacts[i];
        artifactTree.clearAssignedTo(artifactID);
    }
    researcher->data.removeAllArtifacts();
    std::cout << "Researcher " << name << " all artifact returned successfully.\n";
}

void ArtifactManager::handleResearcherLoad(const std::string tokens[], int count)
{
    // Expected: RESEARCHER_LOAD <name>
    // TODO:
    // 1) Find researcher by name.
    // 2) If not found, print error.
    // 3) Otherwise, print number of supervised artifacts in required format.
    if (count != 2) return;
    const std::string &name = tokens[1];
    ResearcherNode *researcher = researcherTree.findResearcher(name);
    if (researcher == nullptr) {
        std::cout << "Error: Researcher " << name << " not found.\n";
        return;
    }
    for (int i; i < researcher->data.numAssigned; i++) {
        int artifactID = researcher->data.assignedArtifacts[i];
        std::cout << "Artifact " << artifactID << "\n";
    }
}

static void matchRarityInorder(ArtifactNode *node, int minRarity)
{
    // it is my helper function for handlematchrarity
    if (!node) return;

    matchRarityInorder(node->left, minRarity);

    if (node->data.rarityLevel >= minRarity)
    {
        std::cout << node->data.artifactID << " "
                  << node->data.name << " "
                  << node->data.rarityLevel << " "
                  << node->data.researchValue << " "
                  << (node->data.assignedToName == "" ? "UNASSIGNED" : node->data.assignedToName)
                  << "\n";
    }

    matchRarityInorder(node->right, minRarity);
}

void ArtifactManager::handleMatchRarity(const std::string tokens[], int count)
{
    // Expected: MATCH_RARITY <minRarity>
    // TODO:
    // Traverse AVL tree and print all artifacts with rarity >= minRarity.
    // You may choose any reasonable order (probably inorder) unless specified otherwise
    // in your PDF. Artifacts may be assigned or unassigned; print as required.
    if (count != 2) return;

    int minRarity;
    minRarity = std::stoi(tokens[1]);
    matchRarityInorder(artifactTree.getRoot(), minRarity);
}

void ArtifactManager::handlePrintUnassigned(const std::string tokens[], int count)
{
    // Expected: PRINT_UNASSIGNED
    // TODO:
    // Print a header if needed, then call artifactTree.printUnassigned().
    if (count != 2) return;
    artifactTree.printUnassigned();
}

void ArtifactManager::handlePrintStats(const std::string tokens[], int count)
{
    // Expected: PRINT_STATS
    // TODO:
    // 1) Compute:
    //    - totalArtifacts (artifactTree.getArtifactCount())
    //    - totalResearchers (researcherTree.getResearcherCount())
    //    - average artifact rarity (floor of totalRarity / totalArtifacts)
    //    - average researcher load (floor of totalLoad / totalResearchers)
    // 2) Print summary lines exactly as in the spec.
    // 3) Then:
    //    - Print researchers using preorder traversal:
    //      researcherTree.traversePreOrderForStats()
    //    - Print artifacts using postorder traversal:
    //      artifactTree.traversePostOrderForStats()
    //    (Exact formatting defined in your PDF.)
    if (count != 1) return;

    std::cout << "--- Researcher Stats ---\n";
    std::cout << "Total Researchers: " << researcherTree.getResearcherCount() << "\n";
    std::cout << "Total Load: " << researcherTree.getTotalLoad() << "\n";

    researcherTree.traversePreOrderForStats();

    std::cout << "--- Artifact Stats ---\n";
    std::cout << "Total Artifacts: " << artifactTree.getArtifactCount() << "\n";
    std::cout << "Total Rarity: " << artifactTree.getTotalRarity() << "\n";

    artifactTree.traversePostOrderForStats();
}

void ArtifactManager::handleClear(const std::string tokens[], int count)
{
    // Expected: CLEAR
    // TODO:
    // Clear both trees and print confirmation message.
    artifactTree.clear();
    researcherTree.clear();
    std::cout << "All data cleared.\n";
    // e.g. "All data cleared."
}
