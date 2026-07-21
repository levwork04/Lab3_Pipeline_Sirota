#include "PipelineRepository.h"

#include <fstream>
#include <iostream>
#include <limits>
#include <utility>

Pipe& PipelineRepository::addPipe(Pipe pipe) {
    const int id = pipe.getId();
    auto result = pipes_.emplace(id, std::move(pipe));
    return result.first->second;
}

CompressorStation& PipelineRepository::addStation(CompressorStation station) {
    const int id = station.getId();
    auto result = stations_.emplace(id, std::move(station));
    return result.first->second;
}

bool PipelineRepository::removePipe(int id) {
    auto it = pipes_.find(id);
    if (it == pipes_.end()) {
        return false;
    }
    if (it->second.isUsedInNetwork()) {
        std::cout << "Cannot delete pipe id=" << id << ": used in network. Disconnect first.\n";
        return false;
    }
    pipes_.erase(it);
    return true;
}

bool PipelineRepository::removeStation(int id) {
    if (stations_.find(id) == stations_.end()) {
        return false;
    }
    for (const auto& [pipeId, pipe] : pipes_) {
        (void)pipeId;
        if (pipe.getFromStationId() == id || pipe.getToStationId() == id) {
            std::cout << "Cannot delete CS id=" << id
                      << ": used in network connection.\n";
            return false;
        }
    }
    stations_.erase(id);
    return true;
}

Pipe* PipelineRepository::findPipeById(int id) {
    auto it = pipes_.find(id);
    return it == pipes_.end() ? nullptr : &it->second;
}

const Pipe* PipelineRepository::findPipeById(int id) const {
    auto it = pipes_.find(id);
    return it == pipes_.end() ? nullptr : &it->second;
}

CompressorStation* PipelineRepository::findStationById(int id) {
    auto it = stations_.find(id);
    return it == stations_.end() ? nullptr : &it->second;
}

const CompressorStation* PipelineRepository::findStationById(int id) const {
    auto it = stations_.find(id);
    return it == stations_.end() ? nullptr : &it->second;
}

std::vector<int> PipelineRepository::findPipeIdsByName(const std::string& namePart) const {
    std::vector<int> ids;
    for (const auto& [id, pipe] : pipes_) {
        if (pipe.matchesName(namePart)) {
            ids.push_back(id);
        }
    }
    return ids;
}

std::vector<int> PipelineRepository::findPipeIdsByRepair(bool underRepair) const {
    std::vector<int> ids;
    for (const auto& [id, pipe] : pipes_) {
        if (pipe.matchesRepairFlag(underRepair)) {
            ids.push_back(id);
        }
    }
    return ids;
}

std::vector<int> PipelineRepository::findStationIdsByName(const std::string& namePart) const {
    std::vector<int> ids;
    for (const auto& [id, station] : stations_) {
        if (station.matchesName(namePart)) {
            ids.push_back(id);
        }
    }
    return ids;
}

std::vector<int> PipelineRepository::findStationIdsByUnusedPercent(double unusedPercent) const {
    std::vector<int> ids;
    for (const auto& [id, station] : stations_) {
        if (station.matchesUnusedPercent(unusedPercent)) {
            ids.push_back(id);
        }
    }
    return ids;
}

void PipelineRepository::clear() {
    pipes_.clear();
    stations_.clear();
}

bool PipelineRepository::saveToFile(const std::string& filePath) const {
    std::ofstream out(filePath);
    if (!out) {
        return false;
    }

    out << pipes_.size() << '\n';
    for (const auto& [id, pipe] : pipes_) {
        (void)id;
        pipe.saveToStream(out);
    }

    out << stations_.size() << '\n';
    for (const auto& [id, station] : stations_) {
        (void)id;
        station.saveToStream(out);
    }
    return true;
}

bool PipelineRepository::loadFromFile(const std::string& filePath) {
    std::ifstream in(filePath);
    if (!in) {
        return false;
    }

    std::size_t pipeCount = 0;
    if (!(in >> pipeCount)) {
        return false;
    }
    in.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    std::map<int, Pipe> loadedPipes;
    for (std::size_t i = 0; i < pipeCount; ++i) {
        Pipe pipe;
        if (!pipe.loadFromStream(in)) {
            return false;
        }
        loadedPipes.emplace(pipe.getId(), std::move(pipe));
    }

    std::size_t stationCount = 0;
    if (!(in >> stationCount)) {
        return false;
    }
    in.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    std::map<int, CompressorStation> loadedStations;
    for (std::size_t i = 0; i < stationCount; ++i) {
        CompressorStation station;
        if (!station.loadFromStream(in)) {
            return false;
        }
        loadedStations.emplace(station.getId(), std::move(station));
    }

    pipes_ = std::move(loadedPipes);
    stations_ = std::move(loadedStations);
    return true;
}
