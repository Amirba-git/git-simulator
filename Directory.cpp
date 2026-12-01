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

File *Directory::findFile(std::string fileName)
{
    for (File &file : files)
    {
        if (file.getName() == fileName)
        {
            return &file;
        }
    }

    return nullptr;
}
const File *Directory::findFile(std::string fileName) const
{
    for (const File &file : files)
    {
        if (file.getName() == fileName)
        {
            return &file;
        }
    }

    return nullptr;
}

Directory *Directory::findDirectory(std::string dirName)
{
    for (Directory &directory : directories)
    {
        if (directory.getName() == dirName)
        {
            return &directory;
        }
    }

    return nullptr;
}

const Directory *Directory::findDirectory(std::string dirName) const
{
    for (const Directory &directory : directories)
    {
        if (directory.getName() == dirName)
        {
            return &directory;
        }
    }

    return nullptr;
}

bool Directory::removeFile(std::string fileName)
{
    for (std::size_t i = 0; i < files.size(); i++)
    {
        if (files[i].getName() == fileName)
        {
            files.erase(files.begin() + i);
            return true;
        }
    }

    return false;
}

const std::vector<File> &Directory::getFiles() const
{
    return files;
}

const std::vector<Directory> &Directory::getDirectories() const
{
    return directories;
}
void Directory::listContents() const
{
    std::cout << "Files:\n";

    for (const File &file : files)
    {
        std::cout << file.getName() << "\n";
    }

    std::cout << "Directories:\n";

    for (const Directory &directory : directories)
    {
        std::cout << directory.getName() << "\n";
    }
}