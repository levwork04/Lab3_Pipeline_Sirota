#pragma once

#include <iostream>
#include <string>
#include <vector>

class Pipe {
public:
    static const std::vector<int>& allowedDiameters();
    static bool isAllowedDiameter(double diameterMm);
    static double readAllowedDiameter();

    Pipe() = default;
    explicit Pipe(int id);

    void readFromConsole();
    void printToConsole() const;
    void setUnderRepair(bool underRepair);
    void setDiameter(double diameterMm);
    void setKilometerMark(const std::string& mark);
    void setLength(double lengthKm);

    int getId() const { return id_; }
    void setId(int id) { id_ = id; }
    void assignNewId();

    const std::string& getKilometerMark() const { return kilometerMark_; }
    double getLength() const { return lengthKm_; }
    double getDiameter() const { return diameterMm_; }
    bool isUnderRepair() const { return underRepair_; }
    bool isUsedInNetwork() const { return fromStationId_ != 0 || toStationId_ != 0; }

    int getFromStationId() const { return fromStationId_; }
    int getToStationId() const { return toStationId_; }
    bool isFree() const;
    bool connectStations(int fromStationId, int toStationId);
    void disconnect();

    bool matchesName(const std::string& namePart) const;
    bool matchesRepairFlag(bool underRepair) const;
    bool matchesDiameter(double diameterMm) const;

    void saveToStream(std::ostream& out) const;
    bool loadFromStream(std::istream& in);

    static int peekNextId() { return nextId_; }
    static void setNextId(int nextId) { nextId_ = nextId; }

private:
    static int nextId_;

    int id_ = 0;
    std::string kilometerMark_;
    double lengthKm_ = 0.0;
    double diameterMm_ = 0.0;
    bool underRepair_ = false;
    int fromStationId_ = 0;
    int toStationId_ = 0;
};
