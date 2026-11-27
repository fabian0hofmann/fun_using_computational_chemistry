#include "readbas.hpp"

#include <algorithm>
#include <cctype>
#include <fstream>
#include <sstream>
#include <stdexcept>

namespace {

std::string lower(std::string s) {
    std::transform(s.begin(), s.end(), s.begin(),
                   [](unsigned char c) { return std::tolower(c); });
    return s;
}

// Whitespace tokenizer over the whole file. Lines whose first non-blank
// character is '*' are comments and are dropped. Line breaks carry no meaning,
// so wrapped coefficient rows are handled automatically.
class TokenStream {
public:
    TokenStream(std::istream& in, std::string filename) : filename_(std::move(filename)) {
        std::string line;
        while (std::getline(in, line)) {
            const size_t first = line.find_first_not_of(" \t\r\n");
            if (first == std::string::npos || line[first] == '*') continue;
            std::istringstream iss(line);
            std::string tok;
            while (iss >> tok) tokens_.push_back(tok);
        }
    }

    [[nodiscard]] bool eof() const { return pos_ >= tokens_.size(); }

    const std::string& peek() const {
        if (eof()) fail("unexpected end of file");
        return tokens_[pos_];
    }

    std::string next() {
        if (eof()) fail("unexpected end of file");
        return tokens_[pos_++];
    }

    double next_double() {
        std::string t = next();
        std::replace_if(t.begin(), t.end(),
                        [](char c) { return c == 'D' || c == 'd'; }, 'e');
        size_t used = 0;
        double v = 0.0;
        try { v = std::stod(t, &used); }
        catch (...) { fail("expected a number but found '" + t + "'"); }
        if (used != t.size()) fail("malformed number '" + t + "'");
        return v;
    }

    int next_int() {
        const std::string t = next();
        size_t used = 0;
        int v = 0;
        try { v = std::stoi(t, &used); }
        catch (...) { fail("expected an integer but found '" + t + "'"); }
        if (used != t.size()) fail("malformed integer '" + t + "'");
        return v;
    }

    [[noreturn]] void fail(const std::string& msg) const {
        throw std::runtime_error("\nFatal error: basis file " + filename_ + ": " + msg +
                                 " (token " + std::to_string(pos_) + ").\n\n");
    }

private:
    std::string filename_;
    std::vector<std::string> tokens_;
    size_t pos_ = 0;
};

// "H", "He.aug-cc-pVDZ.Dunning...", "H/inline" -> "h", "he", "h"
std::string element_from_label(const std::string& label) {
    return lower(label.substr(0, label.find_first_of("./")));
}

ElementBasis read_element(TokenStream& ts) {
    ElementBasis eb;

    // Header: "<label> / inline" (the '/' part may be glued to the label).
    const std::string label = ts.next();
    eb.element = element_from_label(label);
    if (eb.element.empty()) ts.fail("empty element label");
    if (label.find('/') == std::string::npos) {
        if (!ts.eof() && ts.peek()[0] == '/') {
            const std::string slash = ts.next();
            if (slash == "/" ) ts.next();   // consume "inline" (or file name)
        }
    } else if (label.back() == '/') {
        ts.next();
    }

    eb.charge = ts.next_double();
    eb.lmax = ts.next_int() ;
    if (eb.lmax < 0) ts.fail("negative lmax for element " + eb.element);

    // One block per angular momentum, in order l = 0, 1, ..., lmax.
    // Block layout: "nprim ncontr", nprim exponents, then an
    // nprim x ncontr coefficient matrix (row = primitive, column = contraction).
    for (int l = 0; l <= eb.lmax; ++l) {
        const int nprim  = ts.next_int();
        const int ncontr = ts.next_int();
        if (nprim <= 0 || ncontr <= 0)
            ts.fail("invalid block size for element " + eb.element);

        std::vector<double> exps(nprim);
        for (double& e : exps) e = ts.next_double();

        std::vector<std::vector<double>> C(nprim, std::vector<double>(ncontr));
        for (int p = 0; p < nprim; ++p)
            for (int c = 0; c < ncontr; ++c)
                C[p][c] = ts.next_double();

        // Each column is one contracted function; the zeros are padding
        // because all columns share the full exponent list.
        for (int c = 0; c < ncontr; ++c) {
            ShellTemplate sh;
            sh.l = l;
            for (int p = 0; p < nprim; ++p) {
                if (C[p][c] != 0.0) {
                    sh.exponents.push_back(exps[p]);
                    sh.coefficients.push_back(C[p][c]);
                }
            }
            if (sh.exponents.empty())
                ts.fail("contraction with only zero coefficients for element " + eb.element);
            eb.shells.push_back(std::move(sh));
        }
    }

    // Skip anything else up to "End of basis set" (extra keywords etc.).
    while (!ts.eof()) {
        if (lower(ts.next()) == "end") {
            if (lower(ts.next()) != "of" || lower(ts.next()) != "basis" ||
                lower(ts.next()) != "set")
                ts.fail("malformed 'End of basis set' for element " + eb.element);
            return eb;
        }
    }
    ts.fail("missing 'End of basis set' for element " + eb.element);
}

} // namespace

BasisLibrary::BasisLibrary(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open())
        throw std::runtime_error("\nFatal error: No basis file found under name " + filename + ".\n\n");

    TokenStream ts(file, filename);

    while (!ts.eof()) {
        if (lower(ts.next()) != "basis" || lower(ts.next()) != "set")
            ts.fail("expected 'Basis set'");
        ElementBasis eb = read_element(ts);
        const std::string key = eb.element;
        basis_[key] = std::move(eb);
    }

    if (basis_.empty())
        throw std::runtime_error("\nFatal error: No basis set blocks found in " + filename + ".\n\n");
}

bool BasisLibrary::has(const std::string& element) const {
    return basis_.count(lower(element)) > 0;
}

const ElementBasis& BasisLibrary::get(const std::string& element) const {
    const auto it = basis_.find(lower(element));
    if (it == basis_.end())
        throw std::runtime_error("\nFatal error: No basis functions available for element " + element + ".\n\n");
    return it->second;
}