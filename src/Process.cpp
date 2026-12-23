#include "../include/Process.hpp"
#include <csignal>
#include <sys/wait.h>
#include <unistd.h>
#include <cstdio>

int executeProcess(std::vector<std::string> arguments){
    if(arguments.size() < 1){
        return 1;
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
        return 1;
    }
    if(pid == 0){
        execvp(args[0], args.data());

        std::perror("execvp failed");
        _exit(1);

    }
    else if (pid > 0){
        if(waitpid(pid, &status, 0) == -1){
            std::perror("Wait pid failed");
            return 1;
        }

        if(WIFEXITED(status)) return WEXITSTATUS(status);
        else if (WIFSIGNALED(status)) return WTERMSIG(status) + 128;

    }
    return 1;
}