#include "FileSystem.h"
#include <iostream>
#include <sstream>
#include <algorithm>
#include <stdexcept>

namespace
{
    void collectFilePaths(
        const Directory &directory,
        std::string prefix,
        std::vector<std::string> &result)
    {
        // جمع‌آوری فایل‌های همین پوشه
        for (const File &file : directory.getFiles())
        {
            if (prefix.empty())
            {
                result.push_back(file.getName());
            }
            else
            {
                result.push_back(prefix + "/" + file.getName());
            }
        }

        // ورود بازگشتی به زیرپوشه‌ها
        for (const Directory &subDirectory : directory.getDirectories())
        {
            std::string newPrefix;

            if (prefix.empty())
            {
                newPrefix = subDirectory.getName();
            }
            else
            {
                newPrefix = prefix + "/" + subDirectory.getName();
            }

            collectFilePaths(subDirectory, newPrefix, result);
        }
    }
}

FileSystem::FileSystem() : root("/")
{
}

Directory *FileSystem::getCurrentDirectory()
{
    Directory *current = &root;

    for (const std::string &name : currentPath)
    {
        current = current->findDirectory(name);

        if (current == nullptr)
        {
            throw std::runtime_error("Directory not found");
        }
    }

    return current;
}

const Directory *FileSystem::getDirectoryByPath(std::string path) const
{
    const Directory *current = &root;

    if (path == "/")
    {
        return current;
    }

    if (!path.empty() && path[0] == '/')
    {
        path = path.substr(1);
    }

    std::stringstream ss(path);
    std::string directoryName;

    while (std::getline(ss, directoryName, '/'))
    {
        current = current->findDirectory(directoryName);

        if (current == nullptr)
        {
            return nullptr;
        }
    }

    return current;
}
bool FileSystem::fileExists(std::string path) const
{
    std::size_t lastSlash = path.find_last_of('/');

    std::string directoryPath;
    std::string fileName;

    if (lastSlash == std::string::npos)
    {
        directoryPath = getCurrentPath();
        fileName = path;
    }
    else
    {
        directoryPath = path.substr(0, lastSlash);

        if (directoryPath.empty())
        {
            directoryPath = "/";
        }

        fileName = path.substr(lastSlash + 1);
    }

    const Directory *directory = getDirectoryByPath(directoryPath);

    if (directory == nullptr)
    {
        return false;
    }

    return directory->findFile(fileName) != nullptr;
}

void FileSystem::pwd() const
{
    std::cout << "/";

    for (std::size_t i = 0; i < currentPath.size(); i++)
    {
        std::cout << currentPath[i];

        if (i + 1 < currentPath.size())
        {
            std::cout << "/";
        }
    }

    std::cout << '\n';
}

void FileSystem::ls() const
{
    Directory *current =
        const_cast<FileSystem *>(this)->getCurrentDirectory();

    std::vector<std::string> names;

    for (const File &file : current->getFiles())
    {
        names.push_back(file.getName());
    }

    for (const Directory &directory : current->getDirectories())
    {
        names.push_back(directory.getName());
    }

    std::sort(names.begin(), names.end());

    for (const std::string &name : names)
    {
        std::cout << name << '\n';
    }
}

void FileSystem::mkdir(std::string name)
{
    Directory *current = getCurrentDirectory();

    if (name.empty() ||
        name.find_first_not_of(
            "abcdefghijklmnopqrstuvwxyz"
            "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
            "0123456789._-") != std::string::npos ||
        name == "." || name == "..")
    {
        throw std::runtime_error("Invalid directory name");
    }

    if (current->findDirectory(name) != nullptr ||
        current->findFile(name) != nullptr)
    {
        throw std::runtime_error("Name already exists");
    }

    current->addDirectory(Directory(name));
}

void FileSystem::cd(std::string path)
{
    if (path.empty())
    {
        throw std::runtime_error("Path cannot be empty");
    }

    std::vector<std::string> newPath;

    if (path[0] != '/')
    {
        newPath = currentPath;
    }

    std::stringstream input(path);
    std::string part;

    while (std::getline(input, part, '/'))
    {
        if (part.empty() || part == ".")
        {
            continue;
        }

        if (part == "..")
        {
            if (!newPath.empty())
            {
                newPath.pop_back();
            }

            continue;
        }

        if (part.find_first_not_of(
                "abcdefghijklmnopqrstuvwxyz"
                "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
                "0123456789._-") != std::string::npos)
        {
            throw std::runtime_error("Invalid path");
        }

        newPath.push_back(part);

        Directory *current = &root;

        for (const std::string &name : newPath)
        {
            current = current->findDirectory(name);

            if (current == nullptr)
            {
                throw std::runtime_error("Directory not found");
            }
        }
    }

    currentPath = newPath;
}

void FileSystem::touch(std::string name)
{
    Directory *current = getCurrentDirectory();

    if (name.empty() ||
        name.find_first_not_of(
            "abcdefghijklmnopqrstuvwxyz"
            "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
            "0123456789._-") != std::string::npos)
    {
        throw std::runtime_error("Invalid file name");
    }

    if (current->findFile(name) != nullptr)
    {
        return;
    }

    if (current->findDirectory(name) != nullptr)
    {
        throw std::runtime_error("A directory has this name");
    }

    current->addFile(File(name));
}

void FileSystem::echo(
    std::string text,
    std::string fileName,
    bool append)
{
    Directory *current = getCurrentDirectory();

    if (fileName.empty() ||
        fileName.find_first_not_of(
            "abcdefghijklmnopqrstuvwxyz"
            "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
            "0123456789._-") != std::string::npos)
    {
        throw std::runtime_error("Invalid file name");
    }

    if (current->findDirectory(fileName) != nullptr)
    {
        throw std::runtime_error("A directory has this name");
    }

    File *file = current->findFile(fileName);

    if (file == nullptr)
    {
        current->addFile(File(fileName));
        file = current->findFile(fileName);
    }

    if (append)
    {
        file->appendLine(text);
    }
    else
    {
        file->setContent(std::vector<std::string>{text});
    }
}

void FileSystem::cat(std::string fileName) const
{
    Directory *current =
        const_cast<FileSystem *>(this)->getCurrentDirectory();

    File *file = current->findFile(fileName);

    if (file == nullptr)
    {
        throw std::runtime_error("File not found");
    }

    for (const std::string &line : file->getContent())
    {
        std::cout << line << '\n';
    }
}

void FileSystem::rm(std::string name)
{
    Directory *current = getCurrentDirectory();

    if (name.empty() ||
        name.find_first_not_of(
            "abcdefghijklmnopqrstuvwxyz"
            "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
            "0123456789._-") != std::string::npos)
    {
        throw std::runtime_error("Invalid file name");
    }

    if (current->findDirectory(name) != nullptr)
    {
        throw std::runtime_error("Cannot remove a directory");
    }

    if (!current->removeFile(name))
    {
        throw std::runtime_error("File not found");
    }
}

std::string FileSystem::getCurrentPath() const
{
    std::string path = "/";

    for (const std::string &directoryName : currentPath)
    {
        if (path != "/")
        {
            path += "/";
        }

        path += directoryName;
    }

    return path;
}

std::vector<std::string> FileSystem::getFileContent(std::string path) const
{
    std::size_t lastSlash = path.find_last_of('/');

    std::string directoryPath;
    std::string fileName;

    if (lastSlash == std::string::npos)
    {
        directoryPath = getCurrentPath();
        fileName = path;
    }
    else
    {
        directoryPath = path.substr(0, lastSlash);

        if (directoryPath.empty())
        {
            directoryPath = "/";
        }

        fileName = path.substr(lastSlash + 1);
    }

    const Directory *directory = getDirectoryByPath(directoryPath);

    if (directory == nullptr)
    {
        throw std::runtime_error("Directory not found");
    }

    const File *file = directory->findFile(fileName);

    if (file == nullptr)
    {
        throw std::runtime_error("File not found");
    }

    return file->getContent();
}

std::vector<std::string> FileSystem::getAllFilePaths(
    std::string path) const
{
    const Directory *directory = getDirectoryByPath(path);

    if (directory == nullptr)
    {
        throw std::runtime_error("Directory not found");
    }

    std::vector<std::string> result;

    collectFilePaths(*directory, "", result);

    std::sort(result.begin(), result.end());

    return result;
}
