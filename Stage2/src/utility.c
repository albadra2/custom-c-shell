/*
Name: Abdullah Albadry
Student Number: 23450914
I, Abdullah Albadry, acknowledge all of DCU's Academic Integrity Policies.
*/

#include "customshell.h"

void processCommand(char *command) {
    char *args[MAX_ARGS];
    int background = 0;
    char *inputFile = NULL;
    char *outputFile = NULL;
    int append = 0;

    int argCount = parseCommand(command, args, &background, &inputFile, &outputFile, &append);

    if (argCount == 0) return;

    if (strcmp(args[0], "cd") == 0) {
        changeDirectory(args[1]);
    } else if (strcmp(args[0], "clr") == 0) {
        clearScreen();
    } else if (strcmp(args[0], "dir") == 0) {
        listDirectory(args[1]);
    } else if (strcmp(args[0], "environ") == 0) {
        listEnvironment();
    } else if (strcmp(args[0], "echo") == 0) {
        echoCommand(args + 1, argCount - 1);
    } else if (strcmp(args[0], "help") == 0) {
        displayHelp();
    } else if (strcmp(args[0], "pause") == 0) {
        pauseShell();
    } else if (strcmp(args[0], "quit") == 0) {
        exit(0);
    } else {
        executeExternalCommand(args, background, inputFile, outputFile, append);
    }
}

int parseCommand(char *command, char **args, int *background, char **inputFile, char **outputFile, int *append) {
    int count = 0;
    char *token = strtok(command, " \t\n");
    while (token != NULL && count < MAX_ARGS) {
        if (strcmp(token, "&") == 0) {
            *background = 1;
        } else if (strcmp(token, "<") == 0) {
            token = strtok(NULL, " \t\n");
            if (token != NULL) {
                *inputFile = token;
            }
        } else if (strcmp(token, ">") == 0) {
            token = strtok(NULL, " \t\n");
            if (token != NULL) {
                *outputFile = token;
                *append = 0;
            }
        } else if (strcmp(token, ">>") == 0) {
            token = strtok(NULL, " \t\n");
            if (token != NULL) {
                *outputFile = token;
                *append = 1;
            }
        } else {
            args[count++] = token;
        }
        token = strtok(NULL, " \t\n");
    }
    args[count] = NULL;
    return count;
}

void changeDirectory(char *path) {
    if (path == NULL) {
        printf("%s\n", getenv("PWD"));
    } else if (chdir(path) == 0) {
        setenv("PWD", getcwd(NULL, 0), 1);
    } else {
        perror("cd");
    }
}

void clearScreen() {
    printf("\033[H\033[J");
}

void listDirectory(char *path) {
    char command[MAX_COMMAND_LENGTH];
    snprintf(command, sizeof(command), "ls -al %s", path ? path : ".");
    system(command);
}

void listEnvironment() {
    extern char **environ;
    for (char **env = environ; *env != 0; env++) {
        printf("%s\n", *env);
    }
}

void echoCommand(char **args, int count) {
    for (int i = 0; i < count; i++) {
        printf("%s ", args[i]);
    }
    printf("\n");
}

void displayHelp() {
    system("more ../manual/help.txt");
}

void pauseShell() {
    printf("Press Enter to continue...");
    while (getchar() != '\n');
}

void processBatchFile(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Error opening batch file");
        return;
    }

    char command[MAX_COMMAND_LENGTH];
    while (fgets(command, MAX_COMMAND_LENGTH, file)) {
        processCommand(command);
    }

    fclose(file);
}

void executeExternalCommand(char **args, int background, char *inputFile, char *outputFile, int append) {
    pid_t pid = fork();
    if (pid == 0) {
        // Child process
        if (inputFile) {
            FILE *file = fopen(inputFile, "r");
            if (file == NULL) {
                perror("Error opening input file");
                exit(EXIT_FAILURE);
            }
            fclose(file);
            freopen(inputFile, "r", stdin);
        }
        if (outputFile) {
            if (freopen(outputFile, append ? "a" : "w", stdout) == NULL) {
                perror("Error opening output file");
                exit(EXIT_FAILURE);
            }
        }
        setenv("parent", getenv("shell"), 1);
        if (execvp(args[0], args) == -1) {
            perror("execvp");
        }
        exit(EXIT_FAILURE);
    } else if (pid < 0) {
        // Error forking
        perror("fork");
    } else {
        // Parent process
        if (!background) {
            waitpid(pid, NULL, 0);
        }
    }
}
