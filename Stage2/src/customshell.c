/*
Name: Abdullah Albadry
Student Number: 23450914
I, Abdullah Albadry, acknowledge all of DCU's Academic Integrity Policies.
*/

#include "customshell.h"

int main(int argc, char *argv[]) {
    // Set shell environment variable
    char shellPath[MAX_PATH_LENGTH];
    realpath(argv[0], shellPath);
    setenv("shell", shellPath, 1);

    if (argc == 2) {
        // Batch mode
        processBatchFile(argv[1]);
    } else {
        // Interactive mode
        runShell();
    }

    return 0;
}

void runShell() {
    char command[MAX_COMMAND_LENGTH];
    while (1) {
        printf("%s> ", getcwd(NULL, 0));
        if (fgets(command, MAX_COMMAND_LENGTH, stdin) == NULL) {
            break; // Exit on EOF
        }
        processCommand(command);
    }
}
