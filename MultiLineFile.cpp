#include "MultiLineFile.h"

#include <iostream>
#include <utility>

MultiLineFile::MultiLineFile(std::string name_, std::vector<std::string> lines_, bool hidden_)
    : Entry(std::move(name_)), lines(std::move(lines_)) {
    hidden = hidden_;
}

void MultiLineFile::cat() {
    for (const auto& line : lines) {
        std::cout << line << "\n";
    }
}

Entry* MultiLineFile::edit() {
    // Многострочное редактирование.
    // Ввод заканчивается строкой "." (один символ точки) или пустой строкой.
    lines.clear();
    while (true) {
        std::string line;
        std::getline(std::cin, line);
        if (line == "." || line.empty()) {
            break;
        }
        lines.push_back(std::move(line));
    }
    return this;
}

