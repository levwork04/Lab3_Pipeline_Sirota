#include "NetworkGraph.h"
#include "InputUtils.h"

#include <iostream>
#include <map>
#include <queue>
#include <set>
#include <sstream>

std::vector<std::pair<int, int>> NetworkGraph::buildEdges(
    const PipelineRepository& repository) const {
    std::vector<std::pair<int, int>> edges;
    for (const auto& [id, pipe] : repository.pipes()) {
        (void)id;
        if (pipe.isUsedInNetwork()) {
            edges.emplace_back(pipe.getFromStationId(), pipe.getToStationId());
        }
    }
    return edges;
}

bool NetworkGraph::connectStations(int inletCsId,
                                   int outletCsId,
                                   double diameterMm,
                                   PipelineRepository& repository,
                                   std::string& message) {
    if (inletCsId == outletCsId) {
        message = "Inlet and outlet CS must be different.";
        return false;
    }
    if (repository.findStationById(inletCsId) == nullptr) {
        message = "Inlet CS id not found.";
        return false;
    }
    if (repository.findStationById(outletCsId) == nullptr) {
        message = "Outlet CS id not found.";
        return false;
    }
    if (!Pipe::isAllowedDiameter(diameterMm)) {
        message = "Diameter must be 500, 700, 1000 or 1400 mm.";
        return false;
    }

    Pipe* freePipe = nullptr;
    for (auto& [id, pipe] : repository.pipes()) {
        (void)id;
        if (pipe.isFree() && pipe.matchesDiameter(diameterMm)) {
            freePipe = &pipe;
            break;
        }
    }

    if (freePipe == nullptr) {
        std::cout << "No free pipe with diameter " << diameterMm
                  << " mm. Create a new pipe.\n";
        Pipe pipe;
        pipe.assignNewId();
        pipe.setKilometerMark(InputUtils::readLine("Kilometer mark (name): "));
        pipe.setLength(InputUtils::readDouble("Length (km): ", 0.001, 100000.0));
        pipe.setDiameter(diameterMm);
        pipe.setUnderRepair(false);

        if (!pipe.connectStations(inletCsId, outletCsId)) {
            message = "Cannot connect newly created pipe.";
            return false;
        }
        const int newId = pipe.getId();
        repository.addPipe(std::move(pipe));
        message = "Connected CS " + std::to_string(inletCsId) + " -> CS " +
                  std::to_string(outletCsId) + " using new pipe id=" + std::to_string(newId);
        return true;
    }

    if (!freePipe->connectStations(inletCsId, outletCsId)) {
        message = "Cannot connect selected free pipe.";
        return false;
    }
    message = "Connected CS " + std::to_string(inletCsId) + " -> CS " +
              std::to_string(outletCsId) + " using pipe id=" +
              std::to_string(freePipe->getId());
    return true;
}

bool NetworkGraph::disconnectPipe(int pipeId,
                                  PipelineRepository& repository,
                                  std::string& message) {
    Pipe* pipe = repository.findPipeById(pipeId);
    if (pipe == nullptr) {
        message = "Pipe id not found.";
        return false;
    }
    if (!pipe->isUsedInNetwork()) {
        message = "Pipe is not used in the network.";
        return false;
    }
    pipe->disconnect();
    message = "Pipe id=" + std::to_string(pipeId) + " disconnected from network.";
    return true;
}

void NetworkGraph::printConnections(const PipelineRepository& repository) const {
    bool any = false;
    for (const auto& [id, pipe] : repository.pipes()) {
        (void)id;
        if (pipe.isUsedInNetwork()) {
            any = true;
            std::cout << "CS " << pipe.getFromStationId() << " --[pipe "
                      << pipe.getId() << ", " << pipe.getDiameter() << " mm]--> CS "
                      << pipe.getToStationId() << '\n';
        }
    }
    if (!any) {
        std::cout << "Network has no connections.\n";
    }
}

TopoSortResult NetworkGraph::topologicalSort(const PipelineRepository& repository) const {
    TopoSortResult result;
    const auto edges = buildEdges(repository);

    std::set<int> nodes;
    for (const auto& [id, station] : repository.stations()) {
        (void)station;
        nodes.insert(id);
    }
    for (const auto& edge : edges) {
        nodes.insert(edge.first);
        nodes.insert(edge.second);
    }

    if (nodes.empty()) {
        result.success = true;
        result.message = "No CS in network.";
        return result;
    }

    std::map<int, std::vector<int>> adjacency;
    std::map<int, int> indegree;
    for (int node : nodes) {
        indegree[node] = 0;
        adjacency[node] = {};
    }
    for (const auto& edge : edges) {
        adjacency[edge.first].push_back(edge.second);
        ++indegree[edge.second];
    }

    std::queue<int> zeroDegree;
    for (const auto& [node, degree] : indegree) {
        if (degree == 0) {
            zeroDegree.push(node);
        }
    }

    while (!zeroDegree.empty()) {
        const int current = zeroDegree.front();
        zeroDegree.pop();
        result.order.push_back(current);
        for (int next : adjacency[current]) {
            --indegree[next];
            if (indegree[next] == 0) {
                zeroDegree.push(next);
            }
        }
    }

    if (result.order.size() != nodes.size()) {
        result.success = false;
        result.order.clear();
        result.message = "Topological sort failed: cycle detected in the network.";
        return result;
    }

    result.success = true;
    std::ostringstream text;
    text << "Topological order of CS: ";
    for (std::size_t i = 0; i < result.order.size(); ++i) {
        if (i > 0) {
            text << " -> ";
        }
        text << result.order[i];
    }
    result.message = text.str();
    return result;
}
