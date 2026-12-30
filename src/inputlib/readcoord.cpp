//
// Created by fabian on a RE 1 train in Stuttgart Hbf on an overcast but dry late December day.
//

#include "readcoord.hpp"

#include <cctype>
#include <iostream>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <map>

constexpr double ANGSTROM2BOHR = 1.88973;
constexpr double NM2BOHR = 0.188973;
constexpr double PM2BOHR = 188.973;
constexpr double BOHR2BOHR = 1.0;

static const std::map<std::string, double> factors {
    {"bohr", BOHR2BOHR}, {"b", BOHR2BOHR}, {"a0", BOHR2BOHR}, {"au", BOHR2BOHR}, {"atomic", BOHR2BOHR},
    {"angstrom", ANGSTROM2BOHR}, {"a", ANGSTROM2BOHR},
    {"nm", NM2BOHR}, {"nanometers", NM2BOHR}, {"nanometer", NM2BOHR}, {"nanometres", NM2BOHR}, {"nanometre", NM2BOHR},
    {"pm", PM2BOHR}, {"picometers", PM2BOHR}, {"picometer", PM2BOHR}, {"picometres", PM2BOHR}, {"picometre", PM2BOHR}
};

Molecule read_xyz(const std::string& filename) {
    std::ifstream file(filename);
    if (!file) {
        throw std::runtime_error("Cannot open coordinate file " + filename);
    }

    std::string line;
    int n_atoms = 0;
    if (!std::getline(file, line) || !(std::istringstream(line) >> n_atoms) || n_atoms <= 0) {
        throw std::runtime_error(filename + ": line 1 must be a positive atom count");
    }

    Molecule mol;
    std::string unit;
    if (!std::getline(file, unit)) {
        unit = "bohr";
        std::cout << "No coord unit specified, defaulting to " + unit + "\n";
    }

    const auto it = factors.find(unit);
    if (it == factors.end()) {
        throw std::runtime_error("Unsupported unit: " + unit);
    }
    mol.unit_factor = it->second;

    mol.elements.reserve(n_atoms);
    mol.coords.resize(3, n_atoms);

    for (int i = 0; i < n_atoms; ++i) {
        std::string symbol;
        double x, y, z;
        if (!std::getline(file, line) ||
            !(std::istringstream(line) >> symbol >> x >> y >> z)) {
            throw std::runtime_error(filename + ": bad or missing atom on line " +
                                     std::to_string(i + 3));
            }

        // normalize "h" -> "H", "CL" -> "Cl"
        for (char& c : symbol) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
        symbol[0] = static_cast<char>(std::toupper(static_cast<unsigned char>(symbol[0])));

        mol.elements.push_back(symbol);
        mol.coords.col(i) << x, y, z;
    }

    return mol;
}
