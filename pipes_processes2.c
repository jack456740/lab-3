// C program to demonstrate two-way communication using pipes and fork()
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>

int main() {
    int fd1[2]; // Pipe 1: Parent → Child
    int fd2[2]; // Pipe 2: Child → Parent
    pid_t p;

    char fixed_str1[] = "howard.edu";
    char fixed_str2[] = "gobison.org";
    char input_str[100], concat_str[300], second_input[100];

    // Create both pipes
    if (pipe(fd1) == -1 || pipe(fd2) == -1) {
        perror("Pipe creation failed");
        exit(1);
    }

    printf("Other string is: howard.edu\n");
    printf("Input : ");
    scanf("%s", input_str);

    p = fork();

    if (p < 0) {
        perror("Fork failed");
        exit(1);
    }

    // ===========================
    // PARENT PROCESS (P1)
    // ===========================
    else if (p > 0) {
        close(fd1[0]); // Close read end of pipe1
        close(fd2[1]); // Close write end of pipe2

        // Send input string to child
        write(fd1[1], input_str, strlen(input_str) + 1);
        close(fd1[1]); // Done writing

        // Wait for child to finish
        wait(NULL);

        // Read modified string from child
        read(fd2[0], concat_str, sizeof(concat_str));
        close(fd2[0]);

        // Append "gobison.org"
        strcat(concat_str, fixed_str2);

        printf("Output : %s\n", concat_str);
    }

    // ===========================
    // CHILD PROCESS (P2)
    // ===========================
    else {
        close(fd1[1]); // Close write end of pipe1
        close(fd2[0]); // Close read end of pipe2

        // Read the string from parent
        read(fd1[0], concat_str, sizeof(concat_str));

        // Append "howard.edu"
        strcat(concat_str, fixed_str1);
        printf("Output : %s\n", concat_str);

        // Prompt user for additional input
        printf("Input : ");
        scanf("%s", second_input);

        // Append second input
        strcat(concat_str, second_input);

        // Send final string back to parent
        write(fd2[1], concat_str, strlen(concat_str) + 1);

        // Close pipes
        close(fd1[0]);
        close(fd2[1]);

        exit(0);
    }

    return 0;
}
