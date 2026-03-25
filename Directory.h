#ifndef DIRECTORY_H
#define DIRECTORY_H

#include "Entry.h"

#include <vector>

class Directory : public Entry {
private:
    std::vector<Entry*> children;
    Directory* parent;

public:
    Directory(std::string name_, Directory* parent_);
    ~Directory() override;

    void addEntry(Entry* entry);
    Entry* find(const std::string& name_, bool includeHidden = false);

    std::vector<Entry*>& getChildren();
    Directory* getParent() const;

    void list() override;
    void cat() override;
    Entry* edit() override;
    Directory* asDirectory() override;
};

#endif

