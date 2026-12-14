
#ifndef COMMIT_H
#define COMMIT_H

#include <string>
#include <vector>
#include <ctime>

// اطلاعات یک فایل در یک Snapshot
struct FileSnapshot
{
    std::string path;
    std::vector<std::string> content;
};

class Commit
{
private:
    int id;
    std::vector<int> parentIds;

    std::string message;
    std::string authorName;
    std::string authorEmail;

    std::time_t timestamp;

    std::vector<FileSnapshot> snapshot;

public:
    Commit(
        int commitId,
        std::vector<int> parents,
        std::string commitMessage,
        std::string name,
        std::string email,
        std::time_t time,
        std::vector<FileSnapshot> files);

    int getId() const;

    const std::vector<int> &getParentIds() const;

    std::string getMessage() const;

    std::string getAuthorName() const;

    std::string getAuthorEmail() const;

    std::time_t getTimestamp() const;

    const std::vector<FileSnapshot> &getSnapshot() const;
};

#endif
