#include <iostream>
#include "../include/Process.hpp"

int main(){
    std::vector<std::string> strs = {
        "clang++",
        "examples/hello.cpp",
        "-o",
        "hello"
    };
    int result = executeProcess(strs);
    std:: cout << "Exit Code" << result <<'\n';

    if(result == 0){
        executeProcess({"./hello"});
    }

    return 0;
}