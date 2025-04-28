/* ------------------------------------------------------------------------------------ *
 *                                                                                      *
 * EPITECH PROJECT - Tue, Apr, 2025                                                     *
 * Title           - B-OOP-400-LYN-4-1-raytracer-ulysse.couchoud                        *
 * Description     -                                                                    *
 *     commend_pannel                                                                   *
 *                                                                                      *
 * ------------------------------------------------------------------------------------ *
 *                                                                                      *
 *         ░        ░       ░░        ░        ░        ░░      ░░  ░░░░  ░             *
 *         ▒  ▒▒▒▒▒▒▒  ▒▒▒▒  ▒▒▒▒  ▒▒▒▒▒▒▒  ▒▒▒▒  ▒▒▒▒▒▒▒  ▒▒▒▒  ▒  ▒▒▒▒  ▒             *
 *         ▓      ▓▓▓       ▓▓▓▓▓  ▓▓▓▓▓▓▓  ▓▓▓▓      ▓▓▓  ▓▓▓▓▓▓▓        ▓             *
 *         █  ███████  ██████████  ███████  ████  ███████  ████  █  ████  █             *
 *         █        █  ███████        ████  ████        ██      ██  ████  █             *
 *                                                                                      *
 * ------------------------------------------------------------------------------------ */

#include "../include/command_pannel.hpp"

Command::Command()
{
    _buff = "";
}

Command::~Command()
{
}

void Command::main_loop()
{
    while (std::getline(std::cin, _buff)){
        handle_command();
    }
}

void Command::add()
{
}

void Command::remove()
{
}

void Command::pic()
{
}

void Command::handle_command()
{
    if (_buff.find("add") == 0){
        add();
    } else if (_buff.find("remove") == 0){
        remove();
    } else if (_buff.find("pic") == 0){
        pic();
    } else {
        std::cout << _buff << " : Unknow Command" << std::endl;
    }
}
