/*
Name: Abdullah Albadry
Student Number: 23450914
I, Abdullah Albadry, acknowledge all of DCU's Academic Integrity Policies.
*/

#ifndef CUSTOMSHELL_H
#define CUSTOMSHELL_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <limits.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <fcntl.h>

#define MAX_COMMAND_LENGTH 1024
#define MAX_ARGS 64
#define MAX_PATH_LENGTH 1024

void runShell();
void processCommand(char *command);
void processBatchFile(const char *filename);
int parseCommand(char *command, char **args, int *background, char **inputFile, char **outputFile, int *append);
void changeDirectory(char *path);
void clearScreen();
void listDirectory(char *path);
void listEnvironment();
void echoCommand(char **args, int count);
void displayHelp();
void pauseShell();
void executeExternalCommand(char **args, int background, char *inputFile, char *outputFile, int append);

#endif
