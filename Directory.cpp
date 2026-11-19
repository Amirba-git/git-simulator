#include "Directory.h"
#include <iostream>

Directory::Directory(std::string dirName) 
{
    name = dirName;
}

std::string Directory::getName() const 
{
    return name;
}

void Directory::addFile(File file) 
{
    files.push_back(file);
}

void Directory::addDirectory(Directory directory) 
{
    directories.push_back(directory);
}

void Directory::listContents() const 
{
    std::cout << "Files:\n";

    for (const File& file : files) 
    {
        std::cout << file.getName() << "\n";
    }

    std::cout << "Directories:\n";

    for (const Directory& directory : directories) 
    {
        std::cout << directory.getName() << "\n";
    }
    
}