#pragma once

#include <vector>
#include <string>



struct ProcessResult{
    int exitCode;
    int signal = 0;
    long peakMemory;
};

ProcessResult executeProcess(std::vector<std::string> arguments);


