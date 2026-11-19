
#include <iostream>
#include "File.h"
#include "Directory.h"

int main() 
{
    File file("hello.txt");
    file.setContent("Hello World");

    Directory folder("Documents");
    folder.addFile(file);

    std::cout << "File name: "
              << file.getName() << '\n';

    std::cout << "File content: "
              << file.getContent() << '\n';

    std::cout << "\nDirectory contents:\n";
    folder.listContents();

    return 0;
}
