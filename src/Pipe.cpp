#include "Pipe.h"
#include "InputUtils.h"

#include <algorithm>
#include <cctype>
#include <cmath>
#include <iostream>
#include <limits>
#include <sstream>

int Pipe::nextId_ = 1;

namespace {

std::string toLowerCopy(std::string value) {
    std::transform(value.begin(), value.end(), value.begin(),
                   [](unsigned char ch) { return static_cast<char>(std::tolower(ch)); });
    return value;
}

}  // namespace

const std::vector<int>& Pipe::allowedDiameters() {
    static const std::vector<int> diameters = {500, 700, 1000, 1400};
    return diameters;
}

bool Pipe::isAllowedDiameter(double diameterMm) {
    for (int allowed : allowedDiameters()) {
        if (std::fabs(diameterMm - allowed) < 1e-6) {
            return true;
        }
    }
    return false;
}

double Pipe::readAllowedDiameter() {
    std::ostringstream prompt;
    prompt << "Diameter mm (";
    const auto& diameters = allowedDiameters();
    for (std::size_t i = 0; i < diameters.size(); ++i) {
        if (i > 0) {
            prompt << "/";
        }
        prompt << diameters[i];
    }
    prompt << "): ";

    while (true) {
        const double value = InputUtils::readDouble(prompt.str(), 1.0, 10000.0);
        if (isAllowedDiameter(value)) {
            return value;
        }
        std::cout << "Only 500, 700, 1000 or 1400 mm are allowed.\n";
    }
}

Pipe::Pipe(int id) : id_(id) {
    if (id_ >= nextId_) {
        nextId_ = id_ + 1;
    }
}

void Pipe::assignNewId() {
    id_ = nextId_++;
}

void Pipe::readFromConsole() {
    if (id_ == 0) {
        assignNewId();
    }
    kilometerMark_ = InputUtils::readLine("Kilometer mark (name): ");
    lengthKm_ = InputUtils::readDouble("Length (km): ", 0.001, 100000.0);
    diameterMm_ = readAllowedDiameter();
    const int repairChoice = InputUtils::readInt("Under repair? (0 - no, 1 - yes): ", 0, 1);
    underRepair_ = (repairChoice == 1);
    fromStationId_ = 0;
    toStationId_ = 0;
}

void Pipe::printToConsole() const {
    std::cout << "Pipe [id=" << id_ << "]\n"
              << "  Kilometer mark: " << kilometerMark_ << '\n'
              << "  Length: " << lengthKm_ << " km\n"
              << "  Diameter: " << diameterMm_ << " mm\n"
              << "  Under repair: " << (underRepair_ ? "yes" : "no") << '\n'
              << "  Network: ";
    if (isUsedInNetwork()) {
        std::cout << "CS " << fromStationId_ << " -> CS " << toStationId_ << '\n';
    } else {
        std::cout << (underRepair_ ? "not connected (in repair)\n" : "free\n");
    }
}

void Pipe::setUnderRepair(bool underRepair) {
    underRepair_ = underRepair;
}

void Pipe::setDiameter(double diameterMm) {
    diameterMm_ = diameterMm;
}

void Pipe::setKilometerMark(const std::string& mark) {
    kilometerMark_ = mark;
}

void Pipe::setLength(double lengthKm) {
    lengthKm_ = lengthKm;
}

bool Pipe::isFree() const {
    return !isUsedInNetwork() && !underRepair_;
}

bool Pipe::connectStations(int fromStationId, int toStationId) {
    if (!isFree() || fromStationId <= 0 || toStationId <= 0 || fromStationId == toStationId) {
        return false;
    }
    fromStationId_ = fromStationId;
    toStationId_ = toStationId;
    return true;
}

void Pipe::disconnect() {
    fromStationId_ = 0;
    toStationId_ = 0;
}

bool Pipe::matchesName(const std::string& namePart) const {
    return toLowerCopy(kilometerMark_).find(toLowerCopy(namePart)) != std::string::npos;
}

bool Pipe::matchesRepairFlag(bool underRepair) const {
    return underRepair_ == underRepair;
}

bool Pipe::matchesDiameter(double diameterMm) const {
    return std::fabs(diameterMm_ - diameterMm) < 1e-6;
}

void Pipe::saveToStream(std::ostream& out) const {
    out << "PIPE\n"
        << id_ << '\n'
        << kilometerMark_ << '\n'
        << lengthKm_ << '\n'
        << diameterMm_ << '\n'
        << (underRepair_ ? 1 : 0) << '\n'
        << fromStationId_ << '\n'
        << toStationId_ << '\n';
}

bool Pipe::loadFromStream(std::istream& in) {
    std::string marker;
    if (!std::getline(in, marker) || marker != "PIPE") {
        return false;
    }
    int repairFlag = 0;
    if (!(in >> id_)) {
        return false;
    }
    in.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    if (!std::getline(in, kilometerMark_)) {
        return false;
    }
    if (!(in >> lengthKm_ >> diameterMm_ >> repairFlag >> fromStationId_ >> toStationId_)) {
        return false;
    }
    in.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    if (id_ <= 0 || lengthKm_ <= 0.0 || !isAllowedDiameter(diameterMm_) ||
        (repairFlag != 0 && repairFlag != 1) || fromStationId_ < 0 || toStationId_ < 0) {
        return false;
    }
    underRepair_ = (repairFlag == 1);
    if (id_ >= nextId_) {
        nextId_ = id_ + 1;
    }
    return true;
}
