/****************
LE2: Introduction to Unnamed Pipes
****************/
#include <unistd.h> // pipe, fork, dup2, execvp, close
#include <sys/wait.h> // waitpid
#include <cstdio>     // perror
using namespace std;

int main () {
    // lists all the files in the root directory in the long format
    char* cmd1[] = {(char*) "ls", (char*) "-al", (char*) "/", nullptr};
    // translates all input from lowercase to uppercase
    char* cmd2[] = {(char*) "tr", (char*) "a-z", (char*) "A-Z", nullptr};

    // TODO: add functionality
    // Create pipe
    int fd[2];
    if (pipe(fd) == -1) { perror("pipe"); return 1; }

    // Create child to run first command
    pid_t c1 = fork();
    if (c1 == -1) { perror("fork c1"); return 1; }
    if (c1 == 0) {
        // In child, redirect output to write end of pipe
        // Close the read end of the pipe on the child side.
        close(fd[0]); // child1 doesn't read
        if (dup2(fd[1], STDOUT_FILENO) == -1) { perror("dup2 c1"); _exit(1); }
        close(fd[1]);

        // In child, execute the command
        execvp(cmd1[0], cmd1);
        perror("execvp cmd1");
        _exit(1);
    }

    // Create another child to run second command
    pid_t c2 = fork();
    if (c2 == -1) { perror("fork c2"); return 1; }
    if (c2 == 0) {
        // In child, redirect input to the read end of the pipe
        // Close the write end of the pipe on the child side.
        close(fd[1]); 
        if (dup2(fd[0], STDIN_FILENO) == -1) { perror("dup2 c2"); _exit(1); }
        close(fd[0]);

        // Execute the second command.
        execvp(cmd2[0], cmd2);
        perror("execvp cmd2");
        _exit(1);
    }

    // Reset the input and output file descriptors of the parent.
    close(fd[0]);
    close(fd[1]);
    int status;
    waitpid(c1, &status, 0);
    waitpid(c2, &status, 0);
    return 0;
}
