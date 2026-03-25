#ifndef MULTILINEFILE_H
#define MULTILINEFILE_H

#include "Entry.h"

#include <string>
#include <vector>

class MultiLineFile : public Entry {
private:
    std::vector<std::string> lines;

public:
    MultiLineFile(std::string name_, std::vector<std::string> lines_ = {}, bool hidden_ = false);

    void cat() override;
    Entry* edit() override;
};

#endif

