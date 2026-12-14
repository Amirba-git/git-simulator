#include "Repository.h"
#include <stdexcept>
#include <algorithm>
#include <iostream>
#include <ctime>

namespace
{
    // بررسی اینکه پوشه جاری داخل مخزن باشد
    std::string getRelativeCurrentPath(
        FileSystem *fs,
        const std::string &repositoryPath)
    {
        std::string currentPath = fs->getCurrentPath();

        bool insideRepository = false;

        if (repositoryPath == "/")
        {
            insideRepository = true;
        }
        else if (currentPath == repositoryPath)
        {
            insideRepository = true;
        }
        else if (
            currentPath.size() > repositoryPath.size() &&
            currentPath.compare(
                0, repositoryPath.size(), repositoryPath) == 0 &&
            currentPath[repositoryPath.size()] == '/')
        {
            insideRepository = true;
        }

        if (!insideRepository)
        {
            throw std::runtime_error(
                "Current directory is outside repository");
        }

        if (currentPath == repositoryPath)
        {
            return "";
        }

        if (repositoryPath == "/")
        {
            return currentPath.substr(1);
        }

        return currentPath.substr(repositoryPath.size() + 1);
    }

    // ساخت مسیر کامل فایل در فایل‌سیستم مجازی
    std::string getAbsoluteFilePath(
        const std::string &repositoryPath,
        const std::string &relativePath)
    {
        if (repositoryPath == "/")
        {
            return "/" + relativePath;
        }

        return repositoryPath + "/" + relativePath;
    }
    bool isInsideDirectory(
        const std::string &filePath,
        const std::string &directoryPath)
    {
        if (directoryPath.empty())
            return true;

        return filePath.size() > directoryPath.size() &&
               filePath.compare(0, directoryPath.size(), directoryPath) == 0 &&
               filePath[directoryPath.size()] == '/';
    }

    const FileSnapshot *findSnapshot(
        const std::vector<FileSnapshot> &files,
        const std::string &path)
    {
        for (const FileSnapshot &file : files)
        {
            if (file.path == path)
                return &file;
        }

        return nullptr;
    }

    bool sameSnapshot(
        const std::vector<FileSnapshot> &first,
        const std::vector<FileSnapshot> &second)
    {
        if (first.size() != second.size())
            return false;

        for (const FileSnapshot &file : first)
        {
            const FileSnapshot *other = findSnapshot(second, file.path);

            if (other == nullptr || other->content != file.content)
                return false;
        }

        return true;
    }
}

// Constructor
Repository::Repository(FileSystem *fs)
{
    fileSystem = fs;

    userName = "";
    userEmail = "";

    repositoryPath = "";

    headCommitId = 0;
    nextCommitId = 1;

    currentBranch = "main";
}

// تنظیم نام کاربر
void Repository::configUserName(std::string name)
{
    if (name.empty())
    {
        throw std::runtime_error("Username cannot be empty");
    }

    userName = name;
}

// تنظیم ایمیل کاربر
void Repository::configUserEmail(std::string email)
{
    if (email.empty())
    {
        throw std::runtime_error("Email cannot be empty");
    }

    userEmail = email;
}

// بررسی فعال بودن مخزن
bool Repository::isInitialized() const
{
    return !repositoryPath.empty();
}

// ایجاد مخزن
void Repository::init()
{
    if (fileSystem == nullptr)
    {
        throw std::runtime_error("File system is not available");
    }

    if (isInitialized())
    {
        throw std::runtime_error("Repository already exists");
    }

    repositoryPath = fileSystem->getCurrentPath();

    currentBranch = "main";

    headCommitId = 0;
    nextCommitId = 1;

    commits.clear();
    stagingArea.clear();
}

// افزودن فایل یا تمام فایل‌های پوشه جاری
void Repository::add(std::string path)
{
    if (!isInitialized())
        throw std::runtime_error("Not a git repository");

    if (fileSystem == nullptr)
        throw std::runtime_error("File system is not available");

    std::string relativeCurrent =
        getRelativeCurrentPath(fileSystem, repositoryPath);

    if (path == ".")
    {
        std::vector<std::string> files =
            fileSystem->getAllFilePaths(fileSystem->getCurrentPath());

        std::vector<std::string> candidates;

        // فایل‌های موجود در Staging
        for (const FileSnapshot &file : stagingArea.getFiles())
        {
            if (isInsideDirectory(file.path, relativeCurrent) ||
                relativeCurrent.empty())
            {
                candidates.push_back(file.path);
            }
        }

        // فایل‌های موجود در آخرین Commit
        for (const Commit &oldCommit : commits)
        {
            if (oldCommit.getId() == headCommitId)
            {
                for (const FileSnapshot &file : oldCommit.getSnapshot())
                {
                    if ((relativeCurrent.empty() ||
                         isInsideDirectory(file.path, relativeCurrent)) &&
                        findSnapshot(stagingArea.getFiles(), file.path) == nullptr)
                    {
                        candidates.push_back(file.path);
                    }
                }

                break;
            }
        }

        // ثبت حذف فایل‌ها
        for (const std::string &candidate : candidates)
        {
            std::string absolutePath =
                getAbsoluteFilePath(repositoryPath, candidate);

            if (!fileSystem->fileExists(absolutePath))
                stagingArea.remove(candidate);
        }

        // ثبت فایل‌های موجود
        for (const std::string &filePath : files)
        {
            std::string relativePath;

            if (relativeCurrent.empty())
                relativePath = filePath;
            else
                relativePath = relativeCurrent + "/" + filePath;

            std::string absolutePath =
                getAbsoluteFilePath(repositoryPath, relativePath);

            FileSnapshot file;
            file.path = relativePath;
            file.content = fileSystem->getFileContent(absolutePath);

            stagingArea.addOrUpdate(file);
        }

        return;
    }

    if (path.empty() ||
        path.find('/') != std::string::npos ||
        path == "." || path == "..")
    {
        throw std::runtime_error("Invalid file name");
    }

    std::string relativePath;

    if (relativeCurrent.empty())
        relativePath = path;
    else
        relativePath = relativeCurrent + "/" + path;

    std::string absolutePath =
        getAbsoluteFilePath(repositoryPath, relativePath);

    if (fileSystem->fileExists(absolutePath))
    {
        FileSnapshot file;
        file.path = relativePath;
        file.content = fileSystem->getFileContent(absolutePath);

        stagingArea.addOrUpdate(file);
        return;
    }

    bool wasTracked =
        stagingArea.contains(relativePath);

    for (const Commit &oldCommit : commits)
    {
        if (oldCommit.getId() == headCommitId)
        {
            if (findSnapshot(oldCommit.getSnapshot(), relativePath) != nullptr)
                wasTracked = true;

            break;
        }
    }

    if (wasTracked)
    {
        stagingArea.remove(relativePath);
        return;
    }

    throw std::runtime_error("File not found");
}
// بازگرداندن وضعیت فایل در Staging
void Repository::reset(std::string path)
{
    if (!isInitialized())
    {
        throw std::runtime_error("Not a git repository");
    }
    if (fileSystem == nullptr)
        throw std::runtime_error("File system is not available");

    if (path.empty() ||
        path.find('/') != std::string::npos ||
        path == "." || path == "..")
    {
        throw std::runtime_error("Invalid file name");
    }

    std::string relativeCurrent =
        getRelativeCurrentPath(fileSystem, repositoryPath);

    std::string relativePath;

    if (relativeCurrent.empty())
    {
        relativePath = path;
    }
    else
    {
        relativePath = relativeCurrent + "/" + path;
    }

    // پیدا کردن آخرین Commit
    const FileSnapshot *oldFile = nullptr;

    for (const Commit &oldCommit : commits)
    {
        if (oldCommit.getId() == headCommitId)
        {
            for (const FileSnapshot &file :
                 oldCommit.getSnapshot())
            {
                if (file.path == relativePath)
                {
                    oldFile = &file;
                    break;
                }
            }

            break;
        }
    }

    // اگر فایل در آخرین Commit وجود داشت
    if (oldFile != nullptr)
    {
        stagingArea.addOrUpdate(*oldFile);
    }
    else
    {
        // در غیر این صورت از Staging حذف می‌شود
        stagingArea.remove(relativePath);
    }
}
void Repository::commit(std::string message)
{
    if (!isInitialized())
        throw std::runtime_error("Not a git repository");

    if (userName.empty() || userEmail.empty())
        throw std::runtime_error("User name and email must be configured");

    if (message.empty())
        throw std::runtime_error("Commit message cannot be empty");

    // بررسی قالب type(scope): description
    size_t openBracket = message.find('(');
    size_t closeBracket = message.find(')');
    size_t colon = message.find(':');

    if (openBracket == std::string::npos ||
        closeBracket == std::string::npos ||
        colon == std::string::npos ||
        openBracket == 0 ||
        closeBracket <= openBracket + 1 ||
        colon != closeBracket + 1 ||
        colon + 2 >= message.size() ||
        message[colon + 1] != ' ')
    {
        throw std::runtime_error("Invalid commit message format");
    }

    std::string type = message.substr(0, openBracket);

    if (type != "feat" &&
        type != "fix" &&
        type != "refactor" &&
        type != "docs" &&
        type != "test" &&
        type != "style" &&
        type != "chore" &&
        type != "perf" &&
        type != "build")
    {
        throw std::runtime_error("Invalid commit type");
    }

    std::string description = message.substr(colon + 2);

    if (description.empty())
        throw std::runtime_error("Commit description cannot be empty");

    const Commit *lastCommit = nullptr;

    for (const Commit &item : commits)
    {
        if (item.getId() == headCommitId)
        {
            lastCommit = &item;
            break;
        }
    }

    std::vector<FileSnapshot> previousSnapshot;

    if (lastCommit != nullptr)
        previousSnapshot = lastCommit->getSnapshot();

    if (sameSnapshot(stagingArea.getFiles(), previousSnapshot))
    {
        std::vector<std::string> workspaceFiles =
            fileSystem->getAllFilePaths(repositoryPath);

        bool hasUntracked = false;
        bool hasModified = false;

        for (const std::string &path : workspaceFiles)
        {
            std::string absolutePath =
                getAbsoluteFilePath(repositoryPath, path);

            const FileSnapshot *staged =
                stagingArea.find(path);

            if (staged == nullptr)
            {
                hasUntracked = true;
                break;
            }

            if (fileSystem->getFileContent(absolutePath) != staged->content)
                hasModified = true;
        }

        if (hasUntracked || hasModified)
            std::cout << "no changes added to commit" << std::endl;
        else
            std::cout << "nothing to commit, working tree clean" << std::endl;

        return;
    }

    std::vector<int> parents;

    if (headCommitId != 0)
        parents.push_back(headCommitId);

    std::vector<FileSnapshot> snapshot = stagingArea.getFiles();

    std::sort(
        snapshot.begin(),
        snapshot.end(),
        [](const FileSnapshot &a, const FileSnapshot &b)
        {
            return a.path < b.path;
        });

    Commit newCommit(
        nextCommitId,
        parents,
        message,
        userName,
        userEmail,
        std::time(nullptr),
        snapshot);

    commits.push_back(newCommit);

    headCommitId = nextCommitId;
    nextCommitId++;

    stagingArea.resetToCommit(newCommit);

    std::cout << "[" << currentBranch << " "
              << newCommit.getId() << "] "
              << newCommit.getMessage() << std::endl;
}

void Repository::status() const
{
    if (!isInitialized())
        throw std::runtime_error("Not a git repository");

    if (fileSystem == nullptr)
        throw std::runtime_error("File system is not available");

    std::cout << "On branch " << currentBranch << std::endl;

    const Commit *lastCommit = nullptr;

    for (const Commit &item : commits)
    {
        if (item.getId() == headCommitId)
        {
            lastCommit = &item;
            break;
        }
    }

    std::vector<FileSnapshot> emptySnapshot;

    const std::vector<FileSnapshot> &previous =
        lastCommit == nullptr ? emptySnapshot : lastCommit->getSnapshot();

    std::vector<std::string> stagedNew;
    std::vector<std::string> stagedModified;
    std::vector<std::string> stagedDeleted;

    // بررسی تغییرات Staging نسبت به آخرین Commit
    for (const FileSnapshot &oldFile : previous)
    {
        const FileSnapshot *staged =
            stagingArea.find(oldFile.path);

        if (staged == nullptr)
            stagedDeleted.push_back(oldFile.path);
        else if (staged->content != oldFile.content)
            stagedModified.push_back(oldFile.path);
    }

    for (const FileSnapshot &file : stagingArea.getFiles())
    {
        if (findSnapshot(previous, file.path) == nullptr)
            stagedNew.push_back(file.path);
    }

    // مرتب‌سازی فایل‌های هر بخش
    std::sort(stagedNew.begin(), stagedNew.end());
    std::sort(stagedModified.begin(), stagedModified.end());
    std::sort(stagedDeleted.begin(), stagedDeleted.end());

    if (!stagedNew.empty() ||
        !stagedModified.empty() ||
        !stagedDeleted.empty())
    {
        std::cout << "\nStaged changes:\n";

        for (const std::string &path : stagedNew)
            std::cout << "  new file: " << path << std::endl;

        for (const std::string &path : stagedModified)
            std::cout << "  modified: " << path << std::endl;

        for (const std::string &path : stagedDeleted)
            std::cout << "  deleted: " << path << std::endl;
    }

    std::vector<std::string> modified;
    std::vector<std::string> deleted;
    std::vector<std::string> untracked;

    std::vector<std::string> workspaceFiles =
        fileSystem->getAllFilePaths(repositoryPath);

    // بررسی تغییرات ثبت‌نشده
    for (const FileSnapshot &stagedFile : stagingArea.getFiles())
    {
        std::string absolutePath =
            getAbsoluteFilePath(repositoryPath, stagedFile.path);

        if (!fileSystem->fileExists(absolutePath))
        {
            deleted.push_back(stagedFile.path);
        }
        else if (
            fileSystem->getFileContent(absolutePath) != stagedFile.content)
        {
            modified.push_back(stagedFile.path);
        }
    }

    // شناسایی فایل‌های Untracked
    for (const std::string &path : workspaceFiles)
    {
        if (stagingArea.find(path) == nullptr &&
            findSnapshot(previous, path) == nullptr)
        {
            untracked.push_back(path);
        }
    }

    std::sort(modified.begin(), modified.end());
    std::sort(deleted.begin(), deleted.end());
    std::sort(untracked.begin(), untracked.end());

    if (!modified.empty() || !deleted.empty())
    {
        std::cout << "\nModified (not staged):\n";

        for (const std::string &path : modified)
            std::cout << "  modified: " << path << std::endl;

        for (const std::string &path : deleted)
            std::cout << "  deleted: " << path << std::endl;
    }

    if (!untracked.empty())
    {
        std::cout << "\nUntracked files:\n";

        for (const std::string &path : untracked)
            std::cout << "  " << path << std::endl;
    }

    // بررسی تمیز بودن مخزن
    if (stagedNew.empty() &&
        stagedModified.empty() &&
        stagedDeleted.empty() &&
        modified.empty() &&
        deleted.empty() &&
        untracked.empty())
    {
        std::cout << "\nnothing to commit, working tree clean" << std::endl;
    }
}

void Repository::log() const
{
    if (!isInitialized())
        throw std::runtime_error("Not a git repository");

    if (headCommitId == 0)
    {
        std::cout << "No commits yet" << std::endl;
        return;
    }

    int currentId = headCommitId;

    while (currentId != 0)
    {
        const Commit *currentCommit = nullptr;

        for (const Commit &item : commits)
        {
            if (item.getId() == currentId)
            {
                currentCommit = &item;
                break;
            }
        }

        if (currentCommit == nullptr)
            break;

        std::cout << "commit " << currentCommit->getId() << std::endl;

        std::cout << "Author: "
                  << currentCommit->getAuthorName()
                  << " <"
                  << currentCommit->getAuthorEmail()
                  << ">" << std::endl;

        // تبدیل زمان به قالب YYYY-MM-DD HH:MM:SS
        std::time_t timestamp = currentCommit->getTimestamp();

        std::tm *timeInfo = std::localtime(&timestamp);

        char date[20];

        if (timeInfo != nullptr &&
            std::strftime(
                date,
                sizeof(date),
                "%Y-%m-%d %H:%M:%S",
                timeInfo) != 0)
        {
            std::cout << "Date: " << date << std::endl;
        }
        else
        {
            std::cout << "Date: Unknown" << std::endl;
        }

        std::cout << "\n    "
                  << currentCommit->getMessage()
                  << "\n"
                  << std::endl;

        const std::vector<int> &parents =
            currentCommit->getParentIds();

        if (parents.empty())
            break;

        currentId = parents[0];
    }
}
