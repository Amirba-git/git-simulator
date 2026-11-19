#include <iostream>
#include <string>
#include <sstream>
#include <exception>
#include "FileSystem.h"

int main() 
{
    FileSystem fs;
    std::string input;

    while (true) 
    {
        std::cout << "$ ";
        std::getline(std::cin, input);

        if (input.empty()) 
        {
            continue;
        }

        std::stringstream commandLine(input);
        std::string command;
        std::string argument;

        commandLine >> command;

        try {
            if (command == "exit") 
            {
                break;
            }
            else if (command == "pwd") 
            {
                fs.pwd();
            }
            else if (command == "ls") 
            {
                fs.ls();
            }
            else if (command == "mkdir") 
            {
                if (!(commandLine >> argument)) 
                {
                    throw std::runtime_error(
                        "Please provide a directory name"
                    );
                }

                fs.mkdir(argument);
            }
            else if (command == "cd") 
            {
                if (!(commandLine >> argument)) 
                {
                    throw std::runtime_error(
                        "Please provide a directory path"
                    );
                }

                fs.cd(argument);
            }
            else if (command == "touch") 
            {
                if (!(commandLine >> argument)) 
                {
                    throw std::runtime_error(
                        "Please provide a file name"
                    );
                }

                fs.touch(argument);
            }
            else {
                throw std::runtime_error("Unknown command");
            }
        }
        catch (const std::exception& error) {
            std::cout << "Error: " << error.what() << '\n';
        }
    }

    std::cout << "Goodbye!\n";
    return 0;
}