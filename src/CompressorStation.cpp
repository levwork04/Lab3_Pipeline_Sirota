#include "CompressorStation.h"
#include "InputUtils.h"

#include <algorithm>
#include <cctype>
#include <cmath>
#include <iostream>
#include <limits>

int CompressorStation::nextId_ = 1;

namespace {

std::string toLowerCopy(std::string value) {
    std::transform(value.begin(), value.end(), value.begin(),
                   [](unsigned char ch) { return static_cast<char>(std::tolower(ch)); });
    return value;
}

}  // namespace

CompressorStation::CompressorStation(int id) : id_(id) {
    if (id_ >= nextId_) {
        nextId_ = id_ + 1;
    }
}

void CompressorStation::readFromConsole() {
    if (id_ == 0) {
        id_ = nextId_++;
    }
    name_ = InputUtils::readLine("CS name: ");
    workshopCount_ = InputUtils::readInt("Number of workshops: ", 1, 1000);
    workshopsInOperation_ = InputUtils::readInt(
        "Workshops in operation (0.." + std::to_string(workshopCount_) + "): ",
        0,
        workshopCount_);
    efficiencyPercent_ = InputUtils::readDouble("Efficiency (0..100 %): ", 0.0, 100.0);
}

void CompressorStation::printToConsole() const {
    std::cout << "Compressor Station [id=" << id_ << "]\n"
              << "  Name: " << name_ << '\n'
              << "  Workshops: " << workshopCount_ << '\n'
              << "  In operation: " << workshopsInOperation_ << '\n'
              << "  Unused workshops: " << unusedWorkshopsPercent() << " %\n"
              << "  Efficiency: " << efficiencyPercent_ << " %\n";
}

bool CompressorStation::startWorkshop() {
    if (workshopsInOperation_ >= workshopCount_) {
        std::cout << "Cannot start workshop: all workshops are already running.\n";
        return false;
    }
    ++workshopsInOperation_;
    std::cout << "Workshop started. In operation: " << workshopsInOperation_
              << " / " << workshopCount_ << '\n';
    return true;
}

bool CompressorStation::stopWorkshop() {
    if (workshopsInOperation_ <= 0) {
        std::cout << "Cannot stop workshop: no workshops are running.\n";
        return false;
    }
    --workshopsInOperation_;
    std::cout << "Workshop stopped. In operation: " << workshopsInOperation_
              << " / " << workshopCount_ << '\n';
    return true;
}

double CompressorStation::unusedWorkshopsPercent() const {
    if (workshopCount_ <= 0) {
        return 0.0;
    }
    const int unused = workshopCount_ - workshopsInOperation_;
    return (100.0 * unused) / workshopCount_;
}

bool CompressorStation::matchesName(const std::string& namePart) const {
    return toLowerCopy(name_).find(toLowerCopy(namePart)) != std::string::npos;
}

bool CompressorStation::matchesUnusedPercent(double targetPercent, double epsilon) const {
    return std::fabs(unusedWorkshopsPercent() - targetPercent) <= epsilon;
}

void CompressorStation::saveToStream(std::ostream& out) const {
    out << "CS\n"
        << id_ << '\n'
        << name_ << '\n'
        << workshopCount_ << '\n'
        << workshopsInOperation_ << '\n'
        << efficiencyPercent_ << '\n';
}

bool CompressorStation::loadFromStream(std::istream& in) {
    std::string marker;
    if (!std::getline(in, marker) || marker != "CS") {
        return false;
    }
    if (!(in >> id_)) {
        return false;
    }
    in.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    if (!std::getline(in, name_)) {
        return false;
    }
    if (!(in >> workshopCount_ >> workshopsInOperation_ >> efficiencyPercent_)) {
        return false;
    }
    in.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    if (id_ <= 0 || workshopCount_ <= 0 || workshopsInOperation_ < 0 ||
        workshopsInOperation_ > workshopCount_ ||
        efficiencyPercent_ < 0.0 || efficiencyPercent_ > 100.0) {
        return false;
    }
    if (id_ >= nextId_) {
        nextId_ = id_ + 1;
    }
    return true;
}
