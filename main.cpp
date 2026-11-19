
#include <iostream>
#include <vector>
#include <string>
#include "File.h"
#include "Directory.h"

int main() 
{
    File file("hello.txt");

    file.appendLine("Hello World");
    file.appendLine("Welcome to Git Simulator");

    Directory folder("Documents");
    folder.addFile(file);

    std::cout << "File name: "
              << file.getName() << '\n';

    std::cout << "File content:\n";

    for (const std::string& line : file.getContent()) 
    {
        std::cout << line << '\n';
    }

    std::cout << "\nDirectory contents:\n";
    folder.listContents();

    return 0;
}
