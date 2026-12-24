#include "../include/Process.hpp"

#include <sys/wait.h>
#include <unistd.h>
#include <cstdio>
#include <sys/resource.h>


ProcessResult executeProcess(std::vector<std::string> arguments){
    if(arguments.empty()){
        return {1,0};
    }
    std::vector<char* > args;
    for(auto& x : arguments){
        args.push_back(x.data());
    }
    args.push_back(nullptr);
    pid_t pid = fork();
    int status;
    if(pid == -1){
        std::perror("fork failed");
        return {1,0 };
    }
    if(pid == 0){
        execvp(args[0], args.data());

        std::perror("execvp failed");
        _exit(1);

    }
    else if (pid > 0){
        struct rusage usage{};
        if(wait4(pid, &status, 0, &usage) == -1){
            std::perror("Wait4 failed");
            return {1,0};
        }

        if(WIFEXITED(status)) return {WEXITSTATUS(status),0,usage.ru_maxrss};
        else if (WIFSIGNALED(status)){
            int signal = WTERMSIG(status);
            return {WTERMSIG(status) + 128,signal,  usage.ru_maxrss};
    }

    }
    return {1,0};
}