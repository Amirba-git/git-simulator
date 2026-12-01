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

    Directory *getCurrentDirectory();
    const Directory *getDirectoryByPath(std::string path) const;

public:
    FileSystem();

    // Basic file system commands
    void pwd() const;
    void ls() const;
    void mkdir(std::string name);
    void cd(std::string path);
    void touch(std::string name);

    void echo(std::string text, std::string fileName, bool append);
    void cat(std::string fileName) const;
    void rm(std::string name);

    // Interface for Git
    std::string getCurrentPath() const;

    std::vector<std::string> getFileContent(
        std::string path) const;

    std::vector<std::string> getAllFilePaths(
        std::string path) const;

    bool fileExists(std::string path) const;
};

#endif
