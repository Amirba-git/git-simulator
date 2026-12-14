
#include "Commit.h"

Commit::Commit(
    int commitId,
    std::vector<int> parents,
    std::string commitMessage,
    std::string name,
    std::string email,
    std::time_t time,
    std::vector<FileSnapshot> files)
{
    id = commitId;
    parentIds = parents;
    message = commitMessage;
    authorName = name;
    authorEmail = email;
    timestamp = time;
    snapshot = files;
}

int Commit::getId() const
{
    return id;
}

const std::vector<int> &Commit::getParentIds() const
{
    return parentIds;
}

std::string Commit::getMessage() const
{
    return message;
}

std::string Commit::getAuthorName() const
{
    return authorName;
}

std::string Commit::getAuthorEmail() const
{
    return authorEmail;
}

std::time_t Commit::getTimestamp() const
{
    return timestamp;
}

const std::vector<FileSnapshot> &Commit::getSnapshot() const
{
    return snapshot;
}
