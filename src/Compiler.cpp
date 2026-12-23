#include "../include/Compiler.hpp"
#include "../include/Process.hpp"

int Compile(const Config &config){
    std::vector<std::string> argument;
    argument.push_back("clang++"); //Compiler
    argument.push_back(config.filepath_.string());//path
    argument.push_back("-std=c++" + config.cppStandard_); //version
    argument.push_back("-O" + config.optimization_); //optimization
    argument.push_back("-o"); //output file 
    argument.push_back(config.filepath_.stem().string()); //output file name

    return executeProcess(argument);
}
