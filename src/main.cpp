#include "../include/ArgumentParser.hpp"
#include "../include/Compiler.hpp"
#include "../include/Process.hpp"
#include "../include/Session.hpp"
#include <chrono>
#include <csignal>
#include <iostream>

void printHelp(){
    std::cout<<  R"(
Project-X v0.1.0

Usage:
  bl <command> <file> [options]

Commands:
  build       Compile a C++ source file
  run         Compile and execute a C++ source file
  --help      Display this help menu

Options:
  --std=17    Select C++ standard (17, 20, 23)
  -O0         Select optimization level (0-3)
  --stats     Display execution time and peak memory

Examples:
  bl build main.cpp
  bl run main.cpp --std=23 -O2
  bl run main.cpp --stats
)";

}

int main(int argc, const char* argv[]){    

    Config config;
    bool parsingStatus = parseArguments(argc, argv, config);
    
    if(not parsingStatus){
        return 1;
    }

    switch (config.command_){
        case Command::build:
            return Compile(config, config.filepath_.stem());
        case Command:: run:{

            Session session;

            auto executable = session.getDirectory() / config.filepath_.stem() ;    

            int result = Compile(config,executable);

            if(result != 0){
                return result;
            }
            //start timer
            auto start = std::chrono::steady_clock::now();

            ProcessResult execution = executeProcess({executable.string()});

            //stop timer
            auto end = std::chrono::steady_clock::now();
            if(execution.signal != 0){
                switch(execution.signal){
                    case SIGSEGV:
                        std::cerr << "Error: Segmentation Fault\n";
                        break;
                    case SIGABRT:
                        std::cerr << "Error: Abnormal Termination\n";
                        break;
                    case SIGFPE:
                        std::cerr <<"Error: Arithmetic Exception\n";
                        break;
                    case SIGILL:
                        std::cerr <<"Error: Illegal Instruction\n";
                        break;
                    default:
                        std::cerr <<"Error: Unknown Signal\n"
                        <<execution.signal<<'\n';
                        break;
                }
            }
            
            //To calculate the elapsed time:
            if(config.showStats_ ){
                double peakMemory = execution.peakMemory / (1024.0 * 1024.0);
                double elapsed = std::chrono::duration<double,std::milli> (end -start ).count();
                std:: cout << "Execution time: " << elapsed <<"ms\n";
                std::cout<< "Peak Memory: " <<  peakMemory <<"MiB's\n";    
            }
            return execution.exitCode;
        }
        case Command:: help:
            printHelp();
            return 0;
        case Command::unknown:
            return 1;
        
    }
    return 0;
}