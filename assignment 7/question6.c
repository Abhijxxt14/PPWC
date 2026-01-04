/*
 * Question 6:
 * Write the number of file descriptors will be opened for the following code snippet.
 * Verify the descriptor numbers by exploring the fd folder for the process in the 
 * directory /proc/PID.
 *
 * ANSWER:
 * Total File Descriptors opened: 9
 *
 * FD Numbers and their purpose:
 * FD 0: stdin  (standard input)
 * FD 1: stdout (standard output)
 * FD 2: stderr (standard error)
 * FD 3: Read end of first pipe  (fd[0])
 * FD 4: Write end of first pipe (fd[1])
 * FD 5: Read end of second pipe (fs[0])
 * FD 6: Write end of second pipe (fs[1])
 * FD 7: Read end of third pipe  (fds[0])
 * FD 8: Write end of third pipe (fds[1])
 *
 * Detailed Breakdown:
 *
 * Initial state (process starts):
 *   FDs: 0, 1, 2 (stdin, stdout, stderr)
 *
 * After pipe(fd):
 *   Creates 2 new FDs: fd[0]=3 (read end), fd[1]=4 (write end)
 *   FDs: 0, 1, 2, 3, 4
 *
 * After pipe(fs):
 *   Creates 2 new FDs: fs[0]=5 (read end), fs[1]=6 (write end)
 *   FDs: 0, 1, 2, 3, 4, 5, 6
 *
 * After pipe(fds):
 *   Creates 2 new FDs: fds[0]=7 (read end), fds[1]=8 (write end)
 *   FDs: 0, 1, 2, 3, 4, 5, 6, 7, 8
 *
 * Explanation:
 * - pipe() system call creates a unidirectional communication channel
 * - Each pipe() call creates 2 file descriptors:
 *   [0] = read end of the pipe
 *   [1] = write end of the pipe
 * - File descriptors are allocated sequentially from lowest available number
 * - Since 0, 1, 2 are reserved for standard streams, pipes get FDs 3-8
 * - Total: 3 standard FDs + 6 pipe FDs (3 pipes × 2 ends each) = 9 FDs
 * - No file descriptors are closed in this program
 * - Pipes are typically used for inter-process communication (IPC)
 */

#include<stdio.h>
#include<unistd.h>
#include<errno.h>

int main(void)
{
    int fd[2],fs[2],fds[2];
    pipe(fd);
    pipe(fs);
    pipe(fds);
    return 0;
}
