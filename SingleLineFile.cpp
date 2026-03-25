#include "SingleLineFile.h"

#include "MultiLineFile.h"

#include <iostream>
#include <vector>
#include <utility>

SingleLineFile::SingleLineFile(std::string name_,
                               std::string content_,
                               bool hidden_,
                               bool typeResolved_)
    : Entry(std::move(name_)),
      content(std::move(content_)),
      typeResolved(typeResolved_) {
    hidden = hidden_;
}

void SingleLineFile::cat() {
    std::cout << content << "\n";
}

Entry* SingleLineFile::edit() {
    if (!typeResolved) {
        // Первый edit: определяем тип по числу строк до ".".
        // 0..1 строки -> остаёмся SingleLineFile
        // 2+ строк -> заменяем себя на MultiLineFile
        std::vector<std::string> inputLines;
        while (true) {
            std::string line;
            std::getline(std::cin, line);
            // В качестве завершения поддерживаем как '.' , так и пустую строку.
            if (line == "." || line.empty()) {
                break;
            }
            inputLines.push_back(std::move(line));
        }

        if (inputLines.size() <= 1) {
            content = inputLines.empty() ? std::string{} : inputLines[0];
            typeResolved = true;
            return this;
        }

        return new MultiLineFile(name, std::move(inputLines), hidden);
    }

    // Последующие edit:
    // чтобы формат ввода был устойчивым (в т.ч. при завершении строкой '.'),
    // читаем до '.' (или пустой строки) и сохраняем только первую строку.
    std::string firstLine;
    bool hasFirstLine = false;
    while (true) {
        std::string line;
        std::getline(std::cin, line);
        if (line == "." || line.empty()) {
            break;
        }
        if (!hasFirstLine) {
            firstLine = std::move(line);
            hasFirstLine = true;
        }
    }

    content = hasFirstLine ? std::move(firstLine) : std::string{};
    return this;
}

