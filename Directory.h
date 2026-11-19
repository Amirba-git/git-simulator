#ifndef DIRECTORY_H
#define DIRECTORY_H

#include <string>
#include <vector>
#include "File.h"

class Directory 
{
private:
    std::string name;
    std::vector<File> files;
    std::vector<Directory> directories;

public:
    Directory(std::string dirName);

    std::string getName() const;

    void addFile(File file);
    void addDirectory(Directory directory);

    File* findFile(std::string fileName);
    Directory* findDirectory(std::string dirName);

    bool removeFile(std::string fileName);

    const std::vector<File>& getFiles() const;
    const std::vector<Directory>& getDirectories() const;

    void listContents() const;
};

#endif