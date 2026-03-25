#ifndef ENTRY_H
#define ENTRY_H

#include <string>

class Directory;

class Entry {
protected:
    std::string name;
    bool hidden;

public:
    explicit Entry(std::string name_);

    virtual ~Entry();

    const std::string& getName() const;
    void setName(const std::string& newName);

    bool isHidden() const;
    virtual void hide();
    virtual void restore();

    virtual void list();
    virtual void cat();
    virtual Entry* edit();

    virtual Directory* asDirectory();
};

#endif

