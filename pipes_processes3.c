#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

int main(int argc, char *argv[]) {
    int pipe1[2], pipe2[2];
    pid_t pid1, pid2;

    // Validate command-line argument
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <search_term>\n", argv[0]);
        exit(1);
    }

    char *grep_arg = argv[1];
    char *cat_args[] = {"cat", "scores", NULL};
    char *grep_args[] = {"grep", grep_arg, NULL};
    char *sort_args[] = {"sort", NULL};

    // Create first pipe: cat -> grep
    if (pipe(pipe1) == -1) {
        perror("pipe1 failed");
        exit(1);
    }

    // Fork first child (grep)
    pid1 = fork();
    if (pid1 < 0) {
        perror("fork1 failed");
        exit(1);
    }

    if (pid1 == 0) {
        // Inside Child P2 (grep)
        // Create second pipe: grep -> sort
        if (pipe(pipe2) == -1) {
            perror("pipe2 failed");
            exit(1);
        }

        pid2 = fork();
        if (pid2 < 0) {
            perror("fork2 failed");
            exit(1);
        }

        if (pid2 == 0) {
            // Inside Grandchild P3 (sort)
            dup2(pipe2[0], STDIN_FILENO); // read from pipe2
            close(pipe2[1]);              // close write end of pipe2
            close(pipe1[0]); close(pipe1[1]); // not used
            execvp("sort", sort_args);
            perror("execvp sort failed");
            exit(1);
        } 
        else {
            // Back to Child P2 (grep)
            dup2(pipe1[0], STDIN_FILENO); // read from pipe1
            dup2(pipe2[1], STDOUT_FILENO); // write to pipe2
            close(pipe1[1]);  // not writing to pipe1
            close(pipe2[0]);  // not reading from pipe2
            execvp("grep", grep_args);
            perror("execvp grep failed");
            exit(1);
        }
    } 
    else {
        // Parent process P1 (cat)
        dup2(pipe1[1], STDOUT_FILENO); // write to pipe1
        close(pipe1[0]);  // not reading
        execvp("cat", cat_args);
        perror("execvp cat failed");
        exit(1);
    }

    // Wait for all to finish (optional cleanup)
    wait(NULL);
    wait(NULL);

    return 0;
}
