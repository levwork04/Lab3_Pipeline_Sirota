#pragma once

#include <iostream>
#include <string>

class CompressorStation {
public:
    CompressorStation() = default;
    explicit CompressorStation(int id);

    void readFromConsole();
    void printToConsole() const;
    bool startWorkshop();
    bool stopWorkshop();

    int getId() const { return id_; }
    void setId(int id) { id_ = id; }

    const std::string& getName() const { return name_; }
    int getWorkshopCount() const { return workshopCount_; }
    int getWorkshopsInOperation() const { return workshopsInOperation_; }
    double getEfficiency() const { return efficiencyPercent_; }

    double unusedWorkshopsPercent() const;
    bool matchesName(const std::string& namePart) const;
    bool matchesUnusedPercent(double targetPercent, double epsilon = 0.5) const;

    void saveToStream(std::ostream& out) const;
    bool loadFromStream(std::istream& in);

    static int peekNextId() { return nextId_; }
    static void setNextId(int nextId) { nextId_ = nextId; }

private:
    static int nextId_;

    int id_ = 0;
    std::string name_;
    int workshopCount_ = 0;
    int workshopsInOperation_ = 0;
    double efficiencyPercent_ = 0.0;
};
