Name: Abdullah Albadry
Student Number: 23450914
I, Abdullah Albadry, acknowledge all of DCU's Academic Integrity Policies.


Custom Shell - README
=====================

Overview
--------

This custom shell is a simple command line interpreter implemented in C. It supports a variety of internal commands, external command execution, I/O redirection, and background execution. The shell is designed to provide a basic interface for interacting with the operating system.

Features
--------

1. **Internal Commands**: 
   - `cd [directory]`: Change the current directory.
   - `clr`: Clear the terminal screen.
   - `dir [directory]`: List the contents of a directory.
   - `environ`: Display all environment variables.
   - `echo [text]`: Display text on the screen.
   - `help`: Display the help manual.
   - `pause`: Pause the shell until 'Enter' is pressed.
   - `quit`: Exit the shell.

2. **External Commands**: 
   - Execute external programs using `fork()` and `execvp()`.

3. **I/O Redirection**: 
   - Input redirection using `<`.
   - Output redirection using `>` (overwrite) and `>>` (append).

4. **Background Execution**: 
   - Run commands in the background using `&`.

5. **Batch Mode**: 
   - Execute commands from a file.

Building the Shell
------------------

1. Navigate to the `src` directory of the project.
2. Use the provided `makefile` to build the shell by running the following command: make

This will compile the shell and create a symbolic link for easy execution.

Running the Shell
-----------------

- **Interactive Mode**: 
- Navigate to the `src` directory.
- Run the shell using the symbolic link:
 ```
 ./customshell
 ```

- **Batch Mode**: 
- Provide a file with commands as an argument to execute them in sequence.
- Example:
 ```
 ./customshell batchfile
 ```

Usage Examples
--------------

- **Change Directory**: `cd /home/user`
- **List Directory**: `dir /home/user`
- **Echo Text**: `echo Hello, World!`
- **Run External Command**: `ls -l`
- **Input Redirection**: `cat < input.txt`
- **Output Redirection**: `ls > output.txt`
- **Append Output**: `echo "Hello" >> output.txt`
- **Background Execution**: `sleep 10 &`

Directory Structure
-------------------

- `src/`: Contains source code and makefile.
- `bin/`: Contains the compiled binary.
- `manual/`: Contains the help manual and README.
