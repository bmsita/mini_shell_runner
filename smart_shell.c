#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

#define MAX_INPUT 100
#define MAX_ARGS 10

int main() {
    char input[MAX_INPUT];
    char *args[MAX_ARGS];
    char last_command[MAX_INPUT] = "";

    while (1) {
        char cwd[100];
        getcwd(cwd, sizeof(cwd));
        printf("[%s@MyShell %s]$ ", getenv("USER"), cwd);
        fflush(stdout);

        if (fgets(input, sizeof(input), stdin) == NULL)
            break;

        input[strcspn(input, "\n")] = '\0';
        if (strlen(input) == 0)
            continue; // skip empty

        if (strcmp(input, "exit") == 0)
            break;

        if (strcmp(input, "!!") == 0) {
            if (strlen(last_command) == 0) {
                printf("No previous command.\n");
                continue;
            }
            strcpy(input, last_command);
            printf("Repeating: %s\n", input);
        } else {
            strcpy(last_command, input);
        }

        int i = 0;
        args[i] = strtok(input, " ");
        while (args[i] != NULL && i < MAX_ARGS - 1)
            args[++i] = strtok(NULL, " ");
        args[i] = NULL;

        pid_t pid = fork();
        if (pid == 0) {
            execvp(args[0], args);
            perror("execvp failed");
            exit(1);
        } else if (pid > 0) {
            wait(NULL);
        } else {
            perror("fork failed");
        }
    }

    printf("Goodbye from MyShell!\n");
    return 0;
}
