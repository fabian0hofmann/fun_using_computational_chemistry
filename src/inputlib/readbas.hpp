//
// Created by fabian on 25.10.26.
//

#ifndef READBAS_HPP
#define READBAS_HPP

#include <map>
#include <string>
#include <vector>

struct ShellTemplate {
    int l = 0;
    std::vector<double> exponents;
    std::vector<double> coefficients;
};

struct ElementBasis {
    std::string element;
    double charge = 0.0;
    int lmax = 0;
    std::vector<ShellTemplate> shells;
};

class BasisLibrary {
    public:
        explicit BasisLibrary(const std::string& filename);

        [[nodiscard]] bool has(const std::string& element) const;
        [[nodiscard]] const ElementBasis& get(const std::string& element) const;
        [[nodiscard]] size_t size() const {return basis_.size(); }

    private:
        std::map<std::string, ElementBasis> basis_;
};

#endif //READBAS_HPP
