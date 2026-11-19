#ifndef FILESYSTEM_H
#define FILESYSTEM_H

#include <string>
#include "Directory.h"

class FileSystem {
private:
    Directory root;
    Directory* currentDirectory;

public:
    FileSystem();

    void pwd() const;
    void ls() const;
    void mkdir(std::string name);
    void cd(std::string name);
    void touch(std::string name);
};

#endif