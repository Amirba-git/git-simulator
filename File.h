#ifndef FILE_H
#define FILE_H

#include <string>

class File 
{
private:
    std::string name;
    std::string content;

public:
    File(std::string fileName);

    std::string getName() const;
    std::string getContent() const;

    void setContent(std::string newContent);
};

#endif