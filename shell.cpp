/****************
LE2: Introduction to Unnamed Pipes
****************/
#include <unistd.h> // pipe, fork, dup2, execvp, close
#include <sys/wait.h> // wait
#include <iostream>
using namespace std;

int main () {
    // lists all the files in the root directory in the long format
    char* cmd1[] = {(char*) "ls", (char*) "-al", (char*) "/", nullptr};
    // translates all input from lowercase to uppercase
    char* cmd2[] = {(char*) "tr", (char*) "a-z", (char*) "A-Z", nullptr};

    // TODO: add functionality
    // Create pipe
        int pipefd[2];
        if (pipe(pipefd) == -1) {
            perror("pipe");
            return 1;
        }

    // Create child to run first command
    pid_t child1 = fork();
    if (child1 == -1) {
        perror("fork");
        return 1;
    }
    // In child, redirect output to write end of pipe
    // Close the read end of the pipe on the child side.
    // In child, execute the command
    if (child1 == 0) {
        dup2(pipefd[1], STDOUT_FILENO);
        close(pipefd[0]); //close read end
        close(pipefd[1]); //close original write end
        
        execvp(cmd1[0], cmd1);//ececute the command
        perror("execvp cmd1");
        return 1;
    }

    // Create another child to run second command
    pid_t child2 = fork();
    if (child2 == -1) {
        perror("fork");
        return 1;
    }
    // In child, redirect input to the read end of the pipe
    // Close the write end of the pipe on the child side.
    // Execute the second command.
    if (child2 == 0) {
        dup2(pipefd[0], STDIN_FILENO);
        close(pipefd[0]); //close original read end
        close(pipefd[1]); //close write end
        
        execvp(cmd2[0], cmd2); //execute second command
        perror("execvp cmd2");
        return 1;
    }

    // Reset the input and output file descriptors of the parent.
    close(pipefd[0]); //close read end
    close(pipefd[1]); //close write end
    wait(nullptr);
    wait(nullptr);

    return 0;
}
