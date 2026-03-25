#include "Entry.h"

#include <iostream>
#include <utility>

Entry::Entry(std::string name_)
    : name(std::move(name_)), hidden(false) {}

Entry::~Entry() = default;

const std::string& Entry::getName() const {
    return name;
}

void Entry::setName(const std::string& newName) {
    name = newName;
}

bool Entry::isHidden() const {
    return hidden;
}

void Entry::hide() {
    hidden = true;
}

void Entry::restore() {
    hidden = false;
}

void Entry::list() {}

void Entry::cat() {
    std::cout << "Cannot display content\n";
}

Entry* Entry::edit() {
    std::cout << "Cannot edit this entry\n";
    return this;
}

Directory* Entry::asDirectory() {
    return nullptr;
}

