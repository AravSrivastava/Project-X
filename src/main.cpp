#include "../include/ArgumentParser.hpp"

int main(int argc, const char* argv[]){    

    Config config;
    bool parsingStatus = parseArguments(argc, argv, config);
    
    if(not parsingStatus){
        return 1;
    }
    return 0;
}