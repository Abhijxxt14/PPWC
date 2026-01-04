/*
 * Question 7:
 * State the number of file descriptors will be opened for the below given code.
 * Can you able to show the file descriptors in your machine? [Y → N]
 *
 * ANSWER:
 * If all pipe operations succeed:
 * Total File Descriptors: 9
 *
 * # of Processes: 1
 * FDs with numbers:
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
 * Detailed Execution Flow:
 *
 * 1. Program starts with FDs: 0, 1, 2
 *
 * 2. pipe(fd) is called:
 *    - If successful: fd[0]=3, fd[1]=4
 *    - If fails: prints error, returns 1 (exits)
 *    Current FDs: 0, 1, 2, 3, 4
 *
 * 3. pipe(fs) is called:
 *    - If successful: fs[0]=5, fs[1]=6
 *    - If fails: prints error, returns 2 (exits)
 *    Current FDs: 0, 1, 2, 3, 4, 5, 6
 *
 * 4. pipe(fds) is called:
 *    - If successful: fds[0]=7, fds[1]=8
 *    - If fails: prints error, returns 3 (exits)
 *    Current FDs: 0, 1, 2, 3, 4, 5, 6, 7, 8
 *
 * 5. return 0 (program exits normally)
 *
 * Can you show FDs in your machine?
 * YES - You can view them using: ls -l /proc/PID/fd
 * However, the program exits immediately after creating pipes, so you need to:
 * - Add a pause/sleep/getchar() before return to keep process alive
 * - Run program in background or another terminal
 * - Quickly check: ps aux | grep program_name (get PID)
 * - Then: ls -l /proc/PID/fd
 *
 */

#include<stdio.h>
#include<unistd.h>
#include<errno.h>

int main(void)
{
    int fd[2],fs[2],fds[2];
    if(pipe(fd) == -1){
        perror("Failed to create the pipe");
        return 1;
    }
    if(pipe(fs) == -1){
        perror("Failed to create the pipe");
        return 2;
    }
    if(pipe(fds) == -1){
        perror("Failed to create the pipe");
        return 3;
    }
    return 0;
}
