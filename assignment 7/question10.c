/*
 * Question 10:
 * Develop a program to write and read a message using pipe() for a single process.
 * Hint: No need to use fork() and the main process will create and implement the 
 * pipe for both writing and reading.
 *
 * ANSWER:
 * This program demonstrates inter-process communication using a pipe within a 
 * single process (self-communication).
 *
 * File Descriptors used:
 * FD 0: stdin  (standard input)
 * FD 1: stdout (standard output)
 * FD 2: stderr (standard error)
 * FD 3: Read end of pipe  (pipefd[0])
 * FD 4: Write end of pipe (pipefd[1])
 * Total FDs: 5
 *
 * How it works:
 * 1. pipe(pipefd) creates a unidirectional communication channel
 *    - pipefd[0] is the read end
 *    - pipefd[1] is the write end
 * 2. write() sends data to the write end of the pipe
 * 3. Data is buffered in the pipe (kernel space)
 * 4. read() retrieves data from the read end of the pipe
 * 5. Process reads its own written data
 *
 * Output:
 * "Message written to pipe: Hello from single process!"
 * "Message read from pipe: Hello from single process!"
 *
 * Explanation:
 * - Although pipes are typically used for IPC between processes, a single 
 *   process can write to and read from its own pipe
 * - The pipe acts as a buffer in kernel space
 * - write() to pipefd[1] puts data into the pipe
 * - read() from pipefd[0] retrieves data from the pipe
 * - Buffer is null-terminated to ensure proper string handling
 * - This demonstrates the fundamental mechanics of pipes without fork()
 */

#include <stdio.h>
#include <unistd.h>
#include <string.h>

int main(void) {
    int pipefd[2];  // pipefd[0] = read end, pipefd[1] = write end
    char write_msg[] = "Hello from single process!";
    char read_msg[100];
    
    // Create the pipe
    if (pipe(pipefd) == -1) {
        perror("pipe failed");
        return 1;
    }
    
    // Write message to the pipe
    printf("Message written to pipe: %s\n", write_msg);
    write(pipefd[1], write_msg, strlen(write_msg) + 1);  // +1 for null terminator
    
    // Read message from the pipe
    read(pipefd[0], read_msg, sizeof(read_msg));
    printf("Message read from pipe: %s\n", read_msg);
    
    // Close both ends of the pipe
    close(pipefd[0]);
    close(pipefd[1]);
    
    return 0;
}
