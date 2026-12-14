#include <iostream>
#include <string>
#include <sstream>
#include <exception>
#include <stdexcept>
#include "Filesystem.h"
#include "Repository.h"

int main()
{
    FileSystem fs;
    Repository repo(&fs);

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
                        "Too many arguments");
                }

                break;
            }
            else if (command == "pwd")
            {
                if (commandLine >> extra)
                {
                    throw std::runtime_error(
                        "Too many arguments");
                }

                fs.pwd();
            }
            else if (command == "ls")
            {
                if (commandLine >> extra)
                {
                    throw std::runtime_error(
                        "Too many arguments");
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
                        "Please provide an argument");
                }

                if (commandLine >> extra)
                {
                    throw std::runtime_error(
                        "Too many arguments");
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
                        "Invalid echo syntax");
                }

                std::size_t secondQuote =
                    input.find('"', firstQuote + 1);

                if (secondQuote == std::string::npos)
                {
                    throw std::runtime_error(
                        "Invalid echo syntax");
                }

                std::string text = input.substr(
                    firstQuote + 1,
                    secondQuote - firstQuote - 1);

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
                        "Invalid echo syntax");
                }

                fs.echo(
                    text,
                    fileName,
                    operation == ">>");
            }

            else if (command == "git")
            {
                std::string gitCommand;

                if (!(commandLine >> gitCommand))
                {
                    throw std::runtime_error("Please provide a git command");
                }

                if (gitCommand == "config")
                {
                    std::string key;

                    if (!(commandLine >> key))
                    {
                        throw std::runtime_error("Please provide a config key");
                    }

                    std::size_t firstQuote = input.find('"');
                    std::size_t secondQuote = std::string::npos;

                    if (firstQuote != std::string::npos)
                    {
                        secondQuote = input.find('"', firstQuote + 1);
                    }

                    if (firstQuote == std::string::npos ||
                        secondQuote == std::string::npos ||
                        !input.substr(secondQuote + 1).empty() &&
                            input.find_first_not_of(" \t", secondQuote + 1) != std::string::npos)
                    {
                        throw std::runtime_error("Invalid config syntax");
                    }

                    std::string value = input.substr(
                        firstQuote + 1,
                        secondQuote - firstQuote - 1);

                    if (key == "user.name")
                    {
                        repo.configUserName(value);
                    }
                    else if (key == "user.email")
                    {
                        repo.configUserEmail(value);
                    }
                    else
                    {
                        throw std::runtime_error("Unknown config key");
                    }
                }
                else if (gitCommand == "init")
                {
                    if (commandLine >> extra)
                    {
                        throw std::runtime_error("Too many arguments");
                    }

                    repo.init();
                }
                else if (gitCommand == "add" || gitCommand == "reset")
                {
                    if (!(commandLine >> argument))
                    {
                        throw std::runtime_error("Please provide a file name");
                    }

                    if (commandLine >> extra)
                    {
                        throw std::runtime_error("Too many arguments");
                    }

                    if (gitCommand == "add")
                    {
                        repo.add(argument);
                    }
                    else
                    {
                        repo.reset(argument);
                    }
                }
                else if (gitCommand == "commit")
                {
                    std::string option;

                    if (!(commandLine >> option) || option != "-m")
                    {
                        throw std::runtime_error("Expected -m option");
                    }

                    std::size_t firstQuote = input.find('"');
                    std::size_t secondQuote = std::string::npos;

                    if (firstQuote != std::string::npos)
                    {
                        secondQuote = input.find('"', firstQuote + 1);
                    }

                    if (firstQuote == std::string::npos ||
                        secondQuote == std::string::npos ||
                        input.find_first_not_of(" \t", secondQuote + 1) != std::string::npos)
                    {
                        throw std::runtime_error("Invalid commit message syntax");
                    }

                    std::string message = input.substr(
                        firstQuote + 1,
                        secondQuote - firstQuote - 1);

                    repo.commit(message);
                }
                else if (gitCommand == "status")
                {
                    if (commandLine >> extra)
                    {
                        throw std::runtime_error("Too many arguments");
                    }

                    repo.status();
                }
                else if (gitCommand == "log")
                {
                    if (commandLine >> extra)
                    {
                        throw std::runtime_error("Too many arguments");
                    }

                    repo.log();
                }
                else
                {
                    throw std::runtime_error("Unknown git command");
                }
            }
            else
            {
                throw std::runtime_error("Unknown command");
            }
        }
        catch (const std::exception &error)
        {
            std::cout << "Error: "
                      << error.what() << '\n';
        }
    }

    std::cout << "Goodbye!\n";

    return 0;
}
