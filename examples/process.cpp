#include <iostream>
#include <sys/_types/_pid_t.h>
#include <unistd.h>
/*

Get pid return the process id and getppid returns the parents process id


Why do fork() return differenct values to the parent and child?
Because both process execute the same code, they need a way to distinguish themselves.
Process returns 3 values
>0  Parent process receives the child's pid
0 -> child process
-1 -> process creating failed
*/
int main(){
    std:: cout << "Before Fork" << std:: endl;    
    pid_t pid  = fork();

    std:: cout << "PID: " << getpid() 
        << " | parent PID: "<< getppid() 
        << " | Fork returns: " << pid <<'\n';
    ;

    return 0;
}