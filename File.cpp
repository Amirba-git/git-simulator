#include "File.h"

File::File(std::string fileName) 
{
    name = fileName;
}

std::string File::getName() const 
{
    return name;
}

std::vector<std::string> File::getContent() const 
{
    return content;
}

void File::setContent(std::vector<std::string> newContent) 
{
    content = newContent;
}

void File::appendLine(std::string line) 
{
    content.push_back(line);
}