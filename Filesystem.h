#ifndef FILESYSTEM_H
#define FILESYSTEM_H
#include <string>
#include <vector>
#include "Directory.h"

class FileSystem
{
private:
    Directory root;
    std::vector<std::string> currentPath;

    Directory* getCurrentDirectory();

public:
    FileSystem();

    void pwd() const;
    void ls() const;
    void mkdir(std::string name);
    void cd(std::string path);
    void touch(std::string name);

    void echo(std::string text, std::string fileName, bool append);
    void cat(std::string fileName) const;
    void rm(std::string name);
};

#endif
