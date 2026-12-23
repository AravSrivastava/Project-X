#include "../include/ArgumentParser.hpp"
#include "../include/Compiler.hpp"
#include "../include/Process.hpp"
int main(int argc, const char* argv[]){    

    Config config;
    bool parsingStatus = parseArguments(argc, argv, config);
    
    if(not parsingStatus){
        return 1;
    }

    switch (config.command_){
        case Command::build:
            return Compile(config);
        case Command:: run:{
            int result = Compile(config);
            if(result == 1){
                return 1;
            }
            std::string executable = "./" + config.filepath_.stem().string();
            return executeProcess({executable});
        }
        case Command:: help:
            return 0;
        case Command::unknown:
            return 1;
        
    }
    return 0;
}