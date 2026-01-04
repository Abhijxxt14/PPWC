/*
 * Question 11:
 * Here, use the fork() system call to create a child process. The child process 
 * will write a message into the pipe and the parent process will read the message 
 * from the pipe. The parent process will display the message on stdout. Design a 
 * program to establish the communication using pipe between the processes.
 *
 * ANSWER:
 * This program demonstrates inter-process communication (IPC) between parent and 
 * child processes using pipes.
 *
 * File Descriptors:
 *
 * PARENT PROCESS FDs:
 * FD 0: stdin
 * FD 1: stdout
 * FD 2: stderr
 * FD 3: Read end of pipe (pipefd[0]) - used for reading
 * FD 4: Write end of pipe (pipefd[1]) - closed after fork (not used)
 * Effectively active: 0, 1, 2, 3 (after closing FD 4)
 *
 * CHILD PROCESS FDs:
 * FD 0: stdin
 * FD 1: stdout
 * FD 2: stderr
 * FD 3: Read end of pipe (pipefd[0]) - closed (not used)
 * FD 4: Write end of pipe (pipefd[1]) - used for writing
 * Effectively active: 0, 1, 2, 4 (after closing FD 3)
 *
 * Execution Flow:
 *
 * 1. pipe(pipefd) creates pipe before fork()
 *    - pipefd[0] = read end (FD 3)
 *    - pipefd[1] = write end (FD 4)
 *
 * 2. fork() creates child process
 *    - Both processes inherit both pipe ends
 *
 * 3. CHILD PROCESS (pid == 0):
 *    - Closes read end: close(pipefd[0])
 *    - Writes message to pipe: write(pipefd[1], message, ...)
 *    - Closes write end: close(pipefd[1])
 *    - Exits
 *
 * 4. PARENT PROCESS (pid > 0):
 *    - Closes write end: close(pipefd[1])
 *    - Waits for child to write: wait(NULL)
 *    - Reads message from pipe: read(pipefd[0], buffer, ...)
 *    - Displays message on stdout
 *    - Closes read end: close(pipefd[0])
 *
 * Output:
 * "Child process writing to pipe..."
 * "Parent process reading from pipe..."
 * "Parent received: Hello from child process!"
 *
 * Key Concepts:
 * - Pipes provide unidirectional communication
 * - Each process closes the unused end of the pipe
 * - Child writes, parent reads
 * - wait() ensures child completes before parent reads
 * - Proper closing of pipe ends prevents deadlock and resource leaks
 * - Data flows from child's write end to parent's read end through kernel buffer
 */

#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include <sys/wait.h>

int main(void) {
    int pipefd[2];  // pipefd[0] = read end, pipefd[1] = write end
    pid_t pid;
    char write_msg[] = "Hello from child process!";
    char read_msg[100];
    
    // Create the pipe
    if (pipe(pipefd) == -1) {
        perror("pipe failed");
        return 1;
    }
    
    // Create child process
    pid = fork();
    
    if (pid == -1) {
        perror("fork failed");
        return 1;
    }
    
    if (pid == 0) {
        // CHILD PROCESS
        // Close read end (not needed by child)
        close(pipefd[0]);
        
        printf("Child process writing to pipe...\n");
        // Write message to pipe
        write(pipefd[1], write_msg, strlen(write_msg) + 1);  // +1 for null terminator
        
        // Close write end
        close(pipefd[1]);
        
        return 0;  // Child exits
    }
    else {
        // PARENT PROCESS
        // Close write end (not needed by parent)
        close(pipefd[1]);
        
        // Wait for child to finish writing
        wait(NULL);
        
        printf("Parent process reading from pipe...\n");
        // Read message from pipe
        read(pipefd[0], read_msg, sizeof(read_msg));
        
        // Display message on stdout
        printf("Parent received: %s\n", read_msg);
        
        // Close read end
        close(pipefd[0]);
        
        return 0;
    }
}
