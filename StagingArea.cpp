
#include "StagingArea.h"

// افزودن فایل جدید یا به‌روزرسانی فایل موجود
void StagingArea::addOrUpdate(FileSnapshot file)
{
    for (int i = 0; i < files.size(); i++)
    {
        if (files[i].path == file.path)
        {
            files[i] = file;
            return;
        }
    }

    files.push_back(file);
}

// حذف فایل از Staging Area
void StagingArea::remove(std::string path)
{
    for (int i = 0; i < files.size(); i++)
    {
        if (files[i].path == path)
        {
            files.erase(files.begin() + i);
            return;
        }
    }
}

// بررسی وجود فایل
bool StagingArea::contains(std::string path) const
{
    return find(path) != nullptr;
}

// پیدا کردن فایل
const FileSnapshot *StagingArea::find(std::string path) const
{
    for (int i = 0; i < files.size(); i++)
    {
        if (files[i].path == path)
        {
            return &files[i];
        }
    }

    return nullptr;
}

// دریافت تمام فایل‌ها
const std::vector<FileSnapshot> &StagingArea::getFiles() const
{
    return files;
}

// هماهنگ کردن Staging Area با Snapshot یک Commit
void StagingArea::resetToCommit(const Commit &commit)
{
    files = commit.getSnapshot();
}

// خالی کردن Staging Area
void StagingArea::clear()
{
    files.clear();
}
