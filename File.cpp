#include "File.h"

File::File(std::string fileName) 
{
    name = fileName;
    content = "";
}

std::string File::getName() const 
{
    return name;
}

std::string File::getContent() const 
{
    return content;
}

void File::setContent(std::string newContent) 
{
    content = newContent;
}