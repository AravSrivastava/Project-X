#include <iostream>
#include <unistd.h>
#include <csignal>
#include <sys/wait.h>
#include <cstdio>
#include <sys/resource.h>
int main(){
    int status;    
    pid_t pid = fork();

    if(pid == -1){
        std::perror("Fork Failed");
        return 1;
    }

    if(pid == 0){
        char program[] = "clang++";
        char source[] = "examples/hello.cpp";
        char flag[] = "-o";
        char filename[] = "hello";

        char* args[] = {program, source, flag, filename, nullptr};
    
        execvp(program, args );

        std:: perror("execvp failed");
        _exit(1);

    }
    if(pid > 0){
        //parent process
        if(waitpid(pid, &status, 0) == -1){
            std::perror("waitpid failed");
            return 1;
        }
        if(WIFEXITED(status) and WEXITSTATUS(status) == 0){
            pid_t pid2 = fork();
            if(pid2 == -1){
                std::perror("Second fork error");
                return 1;
            }
            if(pid2 == 0){
                char executable[] = "./hello";
                char *args2[] = {executable, nullptr};
                execvp(executable, args2);

                std::perror("Execution failed");

                _exit(1);
            }

            if(waitpid(pid2,&status,0 ) == -1){
                std::perror("waitpid failed");
                return 1;
            }
        }
        if(WIFEXITED(status)) std:: cout << WEXITSTATUS(status) <<'\n';
        else if(WIFSIGNALED(status)) std:: cout << WTERMSIG(status) <<'\n';
    }
    return 0;
}
