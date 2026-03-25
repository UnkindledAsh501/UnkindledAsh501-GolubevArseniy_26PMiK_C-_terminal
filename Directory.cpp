#include "Directory.h"

#include <iostream>
#include <utility>

Directory::Directory(std::string name_, Directory* parent_)
    : Entry(std::move(name_)), parent(parent_) {}

Directory::~Directory() {
    for (Entry* child : children) {
        delete child;
    }
}

void Directory::addEntry(Entry* entry) {
    children.push_back(entry);
}

Entry* Directory::find(const std::string& name_, bool includeHidden) {
    for (Entry* entry : children) {
        if (entry->getName() == name_) {
            if (includeHidden || !entry->isHidden()) {
                return entry;
            }
        }
    }
    return nullptr;
}

std::vector<Entry*>& Directory::getChildren() {
    return children;
}

Directory* Directory::getParent() const {
    return parent;
}

void Directory::list() {
    for (Entry* entry : children) {
        if (!entry->isHidden()) {
            std::cout << entry->getName() << "\n";
        }
    }
}

void Directory::cat() {
    std::cout << "cat: is a directory: " << name << "\n";
}

Entry* Directory::edit() {
    std::cout << "edit: cannot edit a directory: " << name << "\n";
    return this;
}

Directory* Directory::asDirectory() {
    return this;
}

