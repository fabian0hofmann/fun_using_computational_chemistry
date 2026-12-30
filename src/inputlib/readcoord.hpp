//
// Created by fabian on a RE 1 train in Stuttgart Hbf on an overcast but dry late December day.
//

#ifndef FUN_USING_COMPUTATIONAL_CHEMISTRY_READCOORD_HPP
#define FUN_USING_COMPUTATIONAL_CHEMISTRY_READCOORD_HPP

#include <Eigen/Dense>
#include <string>
#include <vector>

struct Molecule {
    double unit_factor;
    std::vector<std::string> elements;
    Eigen::Matrix3Xd coords;
};

Molecule read_coord(const std::string& filename);

#endif //FUN_USING_COMPUTATIONAL_CHEMISTRY_READCOORD_HPP