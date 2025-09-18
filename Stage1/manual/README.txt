/*
Name: Abdullah Albadry
Student Number: 23450914
I, Abdullah Albadry, acknowledge all of DCU's Academic Integrity Policies.
*/


Custom Shell User Manual

This shell supports the following internal commands:

- cd [directory]: Change the current directory. If no directory is specified, it prints the current directory.
- clr: Clear the screen.
- dir [directory]: List the contents of the specified directory. If no directory is specified, it lists the current directory.
- environ: List all environment variables.
- echo [text]: Print the specified text to the display.
- help: Display this help manual.
- pause: Pause the shell until 'Enter' is pressed.
- quit: Exit the shell.

Batch Mode:
To run the shell in batch mode, provide a batch file as a command-line argument:
../bin/customshell batchfile

Running the Shell:
After compiling the shell using `make` in the `src` directory, you can run the shell with the following command:
../bin/customshell

This command should be executed from the `src` directory, and it will run the shell located in the `bin` directory.
