#include <iostream>
#include <string>
#include <sstream>
#include <exception>
#include <stdexcept>
#include "FileSystem.h"

int main()
{
    FileSystem fs;
    std::string input;

    while (true)
    {
        std::cout << "$ ";

        if (!std::getline(std::cin, input))
        {
            break;
        }

        if (input.empty())
        {
            continue;
        }

        std::stringstream commandLine(input);
        std::string command;
        std::string argument;
        std::string extra;

        commandLine >> command;

        try
        {
            if (command == "exit")
            {
                if (commandLine >> extra)
                {
                    throw std::runtime_error(
                        "Too many arguments"
                    );
                }

                break;
            }
            else if (command == "pwd")
            {
                if (commandLine >> extra)
                {
                    throw std::runtime_error(
                        "Too many arguments"
                    );
                }

                fs.pwd();
            }
            else if (command == "ls")
            {
                if (commandLine >> extra)
                {
                    throw std::runtime_error(
                        "Too many arguments"
                    );
                }

                fs.ls();
            }
            else if (command == "mkdir" ||
                     command == "cd" ||
                     command == "touch" ||
                     command == "cat" ||
                     command == "rm")
            {
                if (!(commandLine >> argument))
                {
                    throw std::runtime_error(
                        "Please provide an argument"
                    );
                }

                if (commandLine >> extra)
                {
                    throw std::runtime_error(
                        "Too many arguments"
                    );
                }

                if (command == "mkdir")
                {
                    fs.mkdir(argument);
                }
                else if (command == "cd")
                {
                    fs.cd(argument);
                }
                else if (command == "touch")
                {
                    fs.touch(argument);
                }
                else if (command == "cat")
                {
                    fs.cat(argument);
                }
                else if (command == "rm")
                {
                    fs.rm(argument);
                }
            }
            else if (command == "echo")
            {
                std::size_t firstQuote = input.find('"');

                if (firstQuote == std::string::npos)
                {
                    throw std::runtime_error(
                        "Invalid echo syntax"
                    );
                }

                std::size_t secondQuote =
                    input.find('"', firstQuote + 1);

                if (secondQuote == std::string::npos)
                {
                    throw std::runtime_error(
                        "Invalid echo syntax"
                    );
                }

                std::string text = input.substr(
                    firstQuote + 1,
                    secondQuote - firstQuote - 1
                );

                std::string remaining =
                    input.substr(secondQuote + 1);

                std::stringstream rest(remaining);

                std::string operation;
                std::string fileName;

                if (!(rest >> operation >> fileName) ||
                    (operation != ">" && operation != ">>") ||
                    (rest >> extra))
                {
                    throw std::runtime_error(
                        "Invalid echo syntax"
                    );
                }

                fs.echo(
                    text,
                    fileName,
                    operation == ">>"
                );
            }
            else
            {
                throw std::runtime_error(
                    "Unknown command"
                );
            }
        }
        catch (const std::exception& error)
        {
            std::cout << "Error: "
                      << error.what() << '\n';
        }
    }

    std::cout << "Goodbye!\n";

    return 0;
}

