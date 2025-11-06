#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include "numstr.hpp"

using std::string;

int main(int argc, char** argv) {

    string fileName;

    // get filename
    if (argc >= 2) {
        fileName = argv[1];
    } else {
        std::cout << "Enter path to test file: ";
        std::getline(std::cin, fileName);
    }

    std::ifstream fin(fileName);
    if (!fin.is_open()) {
        std::cout << "Could not open file: " << fileName << "\n";
        return 1;
    }

    string line;
    int caseNum = 0;

    while (std::getline(fin, line)) {
        if (line.empty()) continue;

        caseNum++;
        std::istringstream iss(line);

        string a, b;
        if (!(iss >> a >> b)) {
            std::cout << "Case " << caseNum << ": invalid line -> " << line << "\n";
            continue;
        }

        bool okA = isValidDouble(a);
        bool okB = isValidDouble(b);

        if (!okA || !okB) {
            if (!okA) std::cout << "Case " << caseNum << ": invalid number -> " << a << "\n";
            if (!okB) std::cout << "Case " << caseNum << ": invalid number -> " << b << "\n";
            continue;
        }

        string na = normalizeDouble(a);
        string nb = normalizeDouble(b);

        string sum = addDoubleStrings(na, nb);

        std::cout << "Case " << caseNum << ": "
                  << na << " + " << nb << " = " << sum << "\n";
    }

    return 0;
}
