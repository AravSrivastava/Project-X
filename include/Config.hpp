#pragma once

#include <filesystem>
#include "Command.hpp"



struct Config{
    
    Command command_;
    std::filesystem::path filepath_;
    std::string cppStandard_;
    std::string optimization_;
    bool showStats_;
    
    Config():
        command_{Command::unknown},
        filepath_{},
        cppStandard_{"23"},
        optimization_{"0"},
        showStats_{false}
        {}


    };