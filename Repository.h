
#ifndef REPOSITORY_H
#define REPOSITORY_H

#include <string>
#include <vector>
#include "Commit.h"
#include "StagingArea.h"
#include "Filesystem.h"

class Repository
{
private:
    FileSystem *fileSystem;

    std::vector<Commit> commits;
    StagingArea stagingArea;

    std::string userName;
    std::string userEmail;

    std::string repositoryPath;

    int headCommitId;
    int nextCommitId;

    std::string currentBranch;

public:
    Repository(FileSystem *fs);

    // User configuration
    void configUserName(std::string name);
    void configUserEmail(std::string email);

    // Repository initialization
    void init();

    // Staging commands
    void add(std::string path);
    void reset(std::string path);

    // Commit commands
    void commit(std::string message);
    void status() const;
    void log() const;

    // Repository state
    bool isInitialized() const;
};

#endif
