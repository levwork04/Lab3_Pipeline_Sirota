#pragma once

#include "CompressorStation.h"
#include "Pipe.h"

#include <map>
#include <string>
#include <vector>

class PipelineRepository {
public:
    Pipe& addPipe(Pipe pipe);
    CompressorStation& addStation(CompressorStation station);

    bool removePipe(int id);
    bool removeStation(int id);

    Pipe* findPipeById(int id);
    const Pipe* findPipeById(int id) const;
    CompressorStation* findStationById(int id);
    const CompressorStation* findStationById(int id) const;

    std::vector<int> findPipeIdsByName(const std::string& namePart) const;
    std::vector<int> findPipeIdsByRepair(bool underRepair) const;
    std::vector<int> findStationIdsByName(const std::string& namePart) const;
    std::vector<int> findStationIdsByUnusedPercent(double unusedPercent) const;

    const std::map<int, Pipe>& pipes() const { return pipes_; }
    const std::map<int, CompressorStation>& stations() const { return stations_; }
    std::map<int, Pipe>& pipes() { return pipes_; }
    std::map<int, CompressorStation>& stations() { return stations_; }

    void clear();
    bool saveToFile(const std::string& filePath) const;
    bool loadFromFile(const std::string& filePath);

private:
    std::map<int, Pipe> pipes_;
    std::map<int, CompressorStation> stations_;
};
