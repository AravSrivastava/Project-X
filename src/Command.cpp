#include "../include/Command.hpp"

Command parseCommand(std::string_view command){
    if(command == "run")  return Command::run;
    if( command == "build") return Command:: build;
    if(command == "--help") return Command::help;
    else return Command::unknown;
}

