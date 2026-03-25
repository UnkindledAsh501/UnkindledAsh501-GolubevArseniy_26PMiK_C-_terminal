#include "Terminal.h"

#include <iostream>
#include <sstream>

Terminal::Terminal()
    : root(new Directory("/", nullptr)), cwd(root) {}

Terminal::~Terminal() {
    delete root;
}

void Terminal::run() {
    runImpl();
}

void Terminal::runImpl() {
    std::string line;
    while (true) {
        std::cout << cwd->getName() << "> ";
        if (!std::getline(std::cin, line)) {
            break;
        }

        if (line.empty()) {
            continue;
        }

        std::istringstream iss(line);
        std::string cmd;
        iss >> cmd;

        if (cmd == "help") {
            printHelp();
        } else if (cmd == "exit") {
            break;
        } else if (cmd == "ls") {
            cmdLs();
        } else if (cmd == "cd") {
            std::string name;
            iss >> name;
            cmdCd(name);
        } else if (cmd == "cat") {
            std::string name;
            iss >> name;
            cmdCat(name);
        } else if (cmd == "touch") {
            std::string name;
            iss >> name;
            cmdTouch(name);
        } else if (cmd == "mkdir") {
            std::string name;
            iss >> name;
            cmdMkdir(name);
        } else if (cmd == "rm") {
            std::string name;
            iss >> name;
            cmdRm(name);
        } else if (cmd == "restore") {
            std::string name;
            iss >> name;
            cmdRestore(name);
        } else if (cmd == "mv") {
            std::string oldName, newName;
            iss >> oldName >> newName;
            cmdMv(oldName, newName);
        } else if (cmd == "edit") {
            std::string name;
            iss >> name;
            cmdEdit(name);
        } else {
            std::cout << "Unknown command: " << cmd << "\n";
        }
    }
}

void Terminal::printHelp() const {
    std::cout
        << "Available commands:\n"
        << "help\n"
        << "exit\n"
        << "ls\n"
        << "cd <name|..|/>\n"
        << "cat <name>\n"
        << "touch <name>\n"
        << "mkdir <name>\n"
        << "rm <name>\n"
        << "restore <name>\n"
        << "mv <oldName> <newName>\n"
        << "edit <name>\n";
}

Entry* Terminal::findInCwd(const std::string& name, bool includeHidden) const {
    return cwd->find(name, includeHidden);
}

void Terminal::cmdLs() const {
    cwd->list();
}

void Terminal::cmdCd(const std::string& name) {
    if (name.empty()) {
        std::cout << "cd: missing argument\n";
        return;
    }

    if (name == "/") {
        cwd = root;
        return;
    }

    if (name == "..") {
        if (cwd->getParent() != nullptr) {
            cwd = cwd->getParent();
        }
        return;
    }

 .
        Entry* entry = findInCwd(name, true);
    if (!entry) {
        std::cout << "cd: no such directory: " << name << "\n";
        return;
    }

    Directory* dir = entry->asDirectory();
    if (!dir) {
        std::cout << "cd: not a directory: " << name << "\n";
        return;
    }

    cwd = dir;
}

void Terminal::cmdCat(const std::string& name) {
    if (name.empty()) {
        std::cout << "cat: missing argument\n";
        return;
    }

    Entry* entry = findInCwd(name, true);
    if (!entry) {
        std::cout << "cat: no such file: " << name << "\n";
        return;
    }

    entry->cat();
}

void Terminal::cmdTouch(const std::string& name) {
    if (name.empty()) {
        std::cout << "touch: missing argument\n";
        return;
    }

    if (findInCwd(name, true) != nullptr) {
        std::cout << "touch: entry already exists: " << name << "\n";
        return;
    }

    cwd->addEntry(new SingleLineFile(name, "", false, false));
}

void Terminal::cmdMkdir(const std::string& name) {
    if (name.empty()) {
        std::cout << "mkdir: missing argument\n";
        return;
    }

    if (findInCwd(name, true) != nullptr) {
        std::cout << "mkdir: entry already exists: " << name << "\n";
        return;
    }

    cwd->addEntry(new Directory(name, cwd));
}

void Terminal::cmdRm(const std::string& name) {
    if (name.empty()) {
        std::cout << "rm: missing argument\n";
        return;
    }

    Entry* entry = findInCwd(name, true);
    if (!entry) {
        std::cout << "rm: no such entry: " << name << "\n";
        return;
    }

    if (entry == root) {
        std::cout << "rm: cannot remove root\n";
        return;
    }

    entry->hide();
}

void Terminal::cmdRestore(const std::string& name) {
    if (name.empty()) {
        std::cout << "restore: missing argument\n";
        return;
    }

    Entry* entry = findInCwd(name, true);
    if (!entry) {
        std::cout << "restore: no such entry: " << name << "\n";
        return;
    }

    entry->restore();
}

void Terminal::cmdMv(const std::string& oldName, const std::string& newName) {
    if (oldName.empty() || newName.empty()) {
        std::cout << "mv: usage: mv <oldName> <newName>\n";
        return;
    }

    Entry* oldEntry = findInCwd(oldName, true);
    if (!oldEntry) {
        std::cout << "mv: no such entry: " << oldName << "\n";
        return;
    }

    Entry* existing = findInCwd(newName, true);
    if (existing != nullptr && existing != oldEntry) {
        std::cout << "mv: destination already exists: " << newName << "\n";
        return;
    }

    oldEntry->setName(newName);
}

void Terminal::replaceEntryInCwd(Entry* oldEntry, Entry* newEntry) {
    auto& children = cwd->getChildren();
    for (Entry*& child : children) {
        if (child == oldEntry) {
            child = newEntry;
            delete oldEntry;
            return;
        }
    }

    delete newEntry;
}

void Terminal::cmdEdit(const std::string& name) {
    if (name.empty()) {
        std::cout << "edit: missing argument\n";
        return;
    }

    Entry* entry = findInCwd(name, true);
    if (!entry) {
        std::cout << "edit: no such file: " << name << "\n";
        return;
    }

    Entry* replacement = entry->edit();
    if (replacement != entry) {
        replaceEntryInCwd(entry, replacement);
    }
}

