//
// Created by fabian on 27.11.26.
//

#include <iostream>
#include "readinp.hpp"
#include "readbas.hpp"

int main() {
    const Input input("job");

    const Keyword* basis = input.get_keyword("basis");
    if (!basis) {
        std::cerr << "Fatal: No $basis keyword in the input file." << std::endl;
        return 1;
    }

    const auto file_it = basis->parameters.find("file");
    if (file_it == basis->parameters.end() || file_it->second.empty()) {
        std::cerr << "Fatal: No basis file specified (use 'file <name>' in $basis)." << std::endl;
        return 1;
    }

    const BasisLibrary library(file_it->second[0]);
    std::cout << "Read basis for " << library.size() << " elements.\n";

    for (const char* el : {"h", "li", "ne"}) {
        const ElementBasis& b = library.get(el);
        std::cout << el << ": lmax = " << b.lmax << ", shells = " << b.shells.size() << "\n";
    }
    return 0;
}