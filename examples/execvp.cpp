#include <iostream>
#include <unistd.h>
#include <cstdio>

int main(){
    char program[] = "fake compiler";
    char option[] = "--version";
    char* args[] = {program, option, nullptr};
    
    /*
    Program specifies which executable to launch and args supplies its command line arguments*/

    execvp(program,args); 
    std::perror("execvp failed");
    return 1;
}