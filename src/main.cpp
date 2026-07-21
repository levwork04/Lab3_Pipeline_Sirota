#include "CompressorStation.h"
#include "InputUtils.h"
#include "Logger.h"
#include "NetworkGraph.h"
#include "Pipe.h"
#include "PipelineRepository.h"

#include <algorithm>
#include <iostream>
#include <sstream>
#include <string>
#include <unordered_set>
#include <vector>

namespace {

void printMenu() {
    std::cout << "\n============== MENU ==============\n"
              << "1.  Add pipe\n"
              << "2.  Add compressor station (CS)\n"
              << "3.  Show all objects\n"
              << "4.  Edit pipe by id\n"
              << "5.  Edit CS by id\n"
              << "6.  Delete pipe by id\n"
              << "7.  Delete CS by id\n"
              << "8.  Search pipes\n"
              << "9.  Search CS\n"
              << "10. Batch edit/delete pipes\n"
              << "11. Connect CS with pipe\n"
              << "12. Disconnect pipe from network\n"
              << "13. Show network connections\n"
              << "14. Topological sort of network\n"
              << "15. Save to file\n"
              << "16. Load from file\n"
              << "0.  Exit\n"
              << "==================================\n";
}

void printPipes(const PipelineRepository& repo, const std::vector<int>& ids) {
    if (ids.empty()) {
        std::cout << "No pipes.\n";
        return;
    }
    for (int id : ids) {
        if (const Pipe* pipe = repo.findPipeById(id)) {
            pipe->printToConsole();
        }
    }
}

void printStations(const PipelineRepository& repo, const std::vector<int>& ids) {
    if (ids.empty()) {
        std::cout << "No compressor stations.\n";
        return;
    }
    for (int id : ids) {
        if (const CompressorStation* station = repo.findStationById(id)) {
            station->printToConsole();
        }
    }
}

std::vector<int> allPipeIds(const PipelineRepository& repo) {
    std::vector<int> ids;
    ids.reserve(repo.pipes().size());
    for (const auto& [id, pipe] : repo.pipes()) {
        (void)pipe;
        ids.push_back(id);
    }
    return ids;
}

std::vector<int> allStationIds(const PipelineRepository& repo) {
    std::vector<int> ids;
    ids.reserve(repo.stations().size());
    for (const auto& [id, station] : repo.stations()) {
        (void)station;
        ids.push_back(id);
    }
    return ids;
}

void showAllObjects(const PipelineRepository& repo, Logger& logger) {
    logger.info("Show all objects");
    std::cout << "\n--- Pipes (" << repo.pipes().size() << ") ---\n";
    printPipes(repo, allPipeIds(repo));
    std::cout << "\n--- CS (" << repo.stations().size() << ") ---\n";
    printStations(repo, allStationIds(repo));
}

void addPipe(PipelineRepository& repo, Logger& logger) {
    Pipe pipe;
    pipe.readFromConsole();
    const int id = pipe.getId();
    repo.addPipe(std::move(pipe));
    logger.info("Added pipe id=" + std::to_string(id));
    std::cout << "Pipe added. id=" << id << '\n';
}

void addStation(PipelineRepository& repo, Logger& logger) {
    CompressorStation station;
    station.readFromConsole();
    const int id = station.getId();
    repo.addStation(std::move(station));
    logger.info("Added CS id=" + std::to_string(id));
    std::cout << "Compressor station added.\n";
}

void editPipeById(PipelineRepository& repo, Logger& logger) {
    if (repo.pipes().empty()) {
        std::cout << "No pipes to edit.\n";
        logger.info("Edit pipe cancelled: empty list");
        return;
    }
    printPipes(repo, allPipeIds(repo));
    const int id = InputUtils::readInt("Pipe id: ", 1, 1000000);
    Pipe* pipe = repo.findPipeById(id);
    if (pipe == nullptr) {
        std::cout << "Pipe id not found.\n";
        logger.error("Edit pipe failed: id=" + std::to_string(id) + " not found");
        return;
    }
    const int repairChoice = InputUtils::readInt("Set under repair? (0 - no, 1 - yes): ", 0, 1);
    if (repairChoice == 1 && pipe->isUsedInNetwork()) {
        std::cout << "Cannot set repair: pipe is used in network. Disconnect first.\n";
        logger.error("Edit pipe id=" + std::to_string(id) + " rejected: in network");
        return;
    }
    pipe->setUnderRepair(repairChoice == 1);
    logger.info("Edited pipe id=" + std::to_string(id) +
                ", underRepair=" + std::to_string(repairChoice));
    std::cout << "Pipe updated.\n";
}

void editStationById(PipelineRepository& repo, Logger& logger) {
    if (repo.stations().empty()) {
        std::cout << "No CS to edit.\n";
        logger.info("Edit CS cancelled: empty list");
        return;
    }
    printStations(repo, allStationIds(repo));
    const int id = InputUtils::readInt("CS id: ", 1, 1000000);
    CompressorStation* station = repo.findStationById(id);
    if (station == nullptr) {
        std::cout << "CS id not found.\n";
        logger.error("Edit CS failed: id=" + std::to_string(id) + " not found");
        return;
    }
    const int action = InputUtils::readInt("Action (1 - start workshop, 2 - stop workshop): ", 1, 2);
    const bool ok = (action == 1) ? station->startWorkshop() : station->stopWorkshop();
    logger.info(std::string("Edit CS id=") + std::to_string(id) +
                (action == 1 ? " start" : " stop") +
                (ok ? " ok" : " rejected"));
}

void deletePipeById(PipelineRepository& repo, Logger& logger) {
    if (repo.pipes().empty()) {
        std::cout << "No pipes to delete.\n";
        return;
    }
    printPipes(repo, allPipeIds(repo));
    const int id = InputUtils::readInt("Pipe id to delete: ", 1, 1000000);
    if (repo.removePipe(id)) {
        std::cout << "Pipe deleted.\n";
        logger.info("Deleted pipe id=" + std::to_string(id));
    } else {
        std::cout << "Pipe id not found.\n";
        logger.error("Delete pipe failed: id=" + std::to_string(id));
    }
}

void deleteStationById(PipelineRepository& repo, Logger& logger) {
    if (repo.stations().empty()) {
        std::cout << "No CS to delete.\n";
        return;
    }
    printStations(repo, allStationIds(repo));
    const int id = InputUtils::readInt("CS id to delete: ", 1, 1000000);
    if (repo.removeStation(id)) {
        std::cout << "CS deleted.\n";
        logger.info("Deleted CS id=" + std::to_string(id));
    } else {
        std::cout << "CS id not found.\n";
        logger.error("Delete CS failed: id=" + std::to_string(id));
    }
}

std::vector<int> searchPipes(PipelineRepository& repo, Logger& logger) {
    if (repo.pipes().empty()) {
        std::cout << "No pipes.\n";
        logger.info("Search pipes: empty");
        return {};
    }

    const int mode = InputUtils::readInt(
        "Filter (1 - by name, 2 - by repair flag): ", 1, 2);
    std::vector<int> ids;
    if (mode == 1) {
        const std::string namePart = InputUtils::readLine("Name part: ");
        ids = repo.findPipeIdsByName(namePart);
        logger.info("Search pipes by name='" + namePart + "', found=" +
                    std::to_string(ids.size()));
    } else {
        const int flag = InputUtils::readInt("Under repair? (0 - no, 1 - yes): ", 0, 1);
        ids = repo.findPipeIdsByRepair(flag == 1);
        logger.info("Search pipes by repair=" + std::to_string(flag) +
                    ", found=" + std::to_string(ids.size()));
    }

    std::cout << "Found: " << ids.size() << '\n';
    printPipes(repo, ids);
    return ids;
}

void searchStations(PipelineRepository& repo, Logger& logger) {
    if (repo.stations().empty()) {
        std::cout << "No CS.\n";
        logger.info("Search CS: empty");
        return;
    }

    const int mode = InputUtils::readInt(
        "Filter (1 - by name, 2 - by unused workshops %): ", 1, 2);
    std::vector<int> ids;
    if (mode == 1) {
        const std::string namePart = InputUtils::readLine("Name part: ");
        ids = repo.findStationIdsByName(namePart);
        logger.info("Search CS by name='" + namePart + "', found=" +
                    std::to_string(ids.size()));
    } else {
        const double unused = InputUtils::readDouble("Unused workshops percent: ", 0.0, 100.0);
        ids = repo.findStationIdsByUnusedPercent(unused);
        logger.info("Search CS by unused%=" + std::to_string(unused) +
                    ", found=" + std::to_string(ids.size()));
    }

    std::cout << "Found: " << ids.size() << '\n';
    printStations(repo, ids);
}

std::vector<int> selectSubset(const std::vector<int>& candidates) {
    std::cout << "Enter pipe ids separated by spaces (subset of found), then Enter:\n";
    std::string line;
    std::getline(std::cin, line);

    std::unordered_set<int> allowed(candidates.begin(), candidates.end());
    std::vector<int> selected;
    std::istringstream input(line);
    int id = 0;
    while (input >> id) {
        if (allowed.count(id) == 0) {
            std::cout << "Id " << id << " is not in found set, skipped.\n";
            continue;
        }
        if (std::find(selected.begin(), selected.end(), id) == selected.end()) {
            selected.push_back(id);
        }
    }
    return selected;
}

void batchEditPipes(PipelineRepository& repo, Logger& logger) {
    std::vector<int> found = searchPipes(repo, logger);
    if (found.empty()) {
        return;
    }

    const int scope = InputUtils::readInt(
        "Apply to (1 - all found, 2 - selected subset): ", 1, 2);
    std::vector<int> targetIds = (scope == 1) ? found : selectSubset(found);
    if (targetIds.empty()) {
        std::cout << "Nothing selected.\n";
        logger.info("Batch edit cancelled: empty selection");
        return;
    }

    const int action = InputUtils::readInt(
        "Action (1 - set repair flag, 2 - delete): ", 1, 2);

    if (action == 1) {
        const int repairChoice =
            InputUtils::readInt("Set under repair? (0 - no, 1 - yes): ", 0, 1);
        for (int id : targetIds) {
            if (Pipe* pipe = repo.findPipeById(id)) {
                if (repairChoice == 1 && pipe->isUsedInNetwork()) {
                    std::cout << "Skip pipe id=" << id << ": used in network.\n";
                    continue;
                }
                pipe->setUnderRepair(repairChoice == 1);
            }
        }
        logger.info("Batch set repair=" + std::to_string(repairChoice) +
                    " for " + std::to_string(targetIds.size()) + " pipes");
        std::cout << "Updated " << targetIds.size() << " pipes.\n";
    } else {
        int deleted = 0;
        for (int id : targetIds) {
            if (repo.removePipe(id)) {
                ++deleted;
            }
        }
        logger.info("Batch deleted " + std::to_string(deleted) + " pipes");
        std::cout << "Deleted " << deleted << " pipes.\n";
    }
}

void connectNetwork(PipelineRepository& repo, NetworkGraph& network, Logger& logger) {
    if (repo.stations().size() < 2) {
        std::cout << "Need at least 2 CS to connect.\n";
        logger.info("Connect cancelled: not enough CS");
        return;
    }
    printStations(repo, allStationIds(repo));
    const int inletId = InputUtils::readInt("Inlet CS id: ", 1, 1000000);
    const int outletId = InputUtils::readInt("Outlet CS id: ", 1, 1000000);
    const double diameter = Pipe::readAllowedDiameter();

    std::string message;
    if (network.connectStations(inletId, outletId, diameter, repo, message)) {
        std::cout << message << '\n';
        logger.info(message);
    } else {
        std::cout << message << '\n';
        logger.error(message);
    }
}

void disconnectNetworkPipe(PipelineRepository& repo, NetworkGraph& network, Logger& logger) {
    network.printConnections(repo);
    const int pipeId = InputUtils::readInt("Pipe id to disconnect: ", 1, 1000000);
    std::string message;
    if (network.disconnectPipe(pipeId, repo, message)) {
        std::cout << message << '\n';
        logger.info(message);
    } else {
        std::cout << message << '\n';
        logger.error(message);
    }
}

void showNetwork(PipelineRepository& repo, NetworkGraph& network, Logger& logger) {
    logger.info("Show network");
    network.printConnections(repo);
}

void runTopoSort(PipelineRepository& repo, NetworkGraph& network, Logger& logger) {
    const TopoSortResult result = network.topologicalSort(repo);
    std::cout << result.message << '\n';
    if (result.success) {
        logger.info(result.message);
    } else {
        logger.error(result.message);
    }
}

void saveData(PipelineRepository& repo, Logger& logger) {
    const std::string filePath = InputUtils::readLine("File name to save: ");
    if (repo.saveToFile(filePath)) {
        std::cout << "Saved to " << filePath << '\n';
        logger.info("Saved to file '" + filePath + "'");
    } else {
        std::cout << "Cannot save to file.\n";
        logger.error("Save failed: '" + filePath + "'");
    }
}

void loadData(PipelineRepository& repo, Logger& logger) {
    const std::string filePath = InputUtils::readLine("File name to load: ");
    if (repo.loadFromFile(filePath)) {
        std::cout << "Loaded from " << filePath << '\n';
        logger.info("Loaded from file '" + filePath + "'");
    } else {
        std::cout << "Cannot load from file (missing or bad format).\n";
        logger.error("Load failed: '" + filePath + "'");
    }
}

}  // namespace

int main() {
    PipelineRepository repository;
    NetworkGraph network;
    Logger logger("actions.log");

    std::cout << "Lab3: gas network + topological sort\n";
    logger.info("Program started");

    while (true) {
        printMenu();
        const int choice = InputUtils::readInt("Choose action: ", 0, 16);
        logger.info("Menu choice=" + std::to_string(choice));

        switch (choice) {
            case 1:
                addPipe(repository, logger);
                break;
            case 2:
                addStation(repository, logger);
                break;
            case 3:
                showAllObjects(repository, logger);
                break;
            case 4:
                editPipeById(repository, logger);
                break;
            case 5:
                editStationById(repository, logger);
                break;
            case 6:
                deletePipeById(repository, logger);
                break;
            case 7:
                deleteStationById(repository, logger);
                break;
            case 8:
                searchPipes(repository, logger);
                break;
            case 9:
                searchStations(repository, logger);
                break;
            case 10:
                batchEditPipes(repository, logger);
                break;
            case 11:
                connectNetwork(repository, network, logger);
                break;
            case 12:
                disconnectNetworkPipe(repository, network, logger);
                break;
            case 13:
                showNetwork(repository, network, logger);
                break;
            case 14:
                runTopoSort(repository, network, logger);
                break;
            case 15:
                saveData(repository, logger);
                break;
            case 16:
                loadData(repository, logger);
                break;
            case 0:
                logger.info("Program exit");
                std::cout << "Bye.\n";
                return 0;
            default:
                logger.error("Unknown menu choice");
                break;
        }
    }
}
