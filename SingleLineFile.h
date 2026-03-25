#ifndef SINGLELINEFILE_H
#define SINGLELINEFILE_H

#include "Entry.h"

#include <string>

class SingleLineFile : public Entry {
private:
    std::string content;
    bool typeResolved;

public:
    SingleLineFile(std::string name_,
                    std::string content_ = "",
                    bool hidden_ = false,
                    bool typeResolved_ = true);

    void cat() override;
    Entry* edit() override;
};

#endif

