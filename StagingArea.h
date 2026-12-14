
#ifndef STAGING_AREA_H
#define STAGING_AREA_H

#include <string>
#include <vector>
#include "Commit.h"

class StagingArea
{
private:
    std::vector<FileSnapshot> files;

public:
    // افزودن فایل جدید یا به‌روزرسانی فایل موجود
    void addOrUpdate(FileSnapshot file);

    // حذف فایل از Staging Area
    void remove(std::string path);

    // بررسی وجود فایل در Staging Area
    bool contains(std::string path) const;

    // پیدا کردن فایل در Staging Area
    const FileSnapshot *find(std::string path) const;

    // دریافت تمام فایل‌های آماده ثبت
    const std::vector<FileSnapshot> &getFiles() const;

    // هماهنگ کردن Staging Area با Snapshot یک Commit
    void resetToCommit(const Commit &commit);

    // خالی کردن Staging Area
    void clear();
};

#endif
