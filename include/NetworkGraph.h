#pragma once

#include "PipelineRepository.h"

#include <string>
#include <utility>
#include <vector>

struct TopoSortResult {
    bool success = false;
    std::vector<int> order;  // CS ids in topological order
    std::string message;
};

class NetworkGraph {
public:
    bool connectStations(int inletCsId,
                         int outletCsId,
                         double diameterMm,
                         PipelineRepository& repository,
                         std::string& message);

    bool disconnectPipe(int pipeId, PipelineRepository& repository, std::string& message);

    void printConnections(const PipelineRepository& repository) const;

    TopoSortResult topologicalSort(const PipelineRepository& repository) const;

private:
    std::vector<std::pair<int, int>> buildEdges(const PipelineRepository& repository) const;
};
