/*
 * Question 3:
 * Check the directory: $ls /proc/PID/fd to find the number of FDs the following 
 * program generates when it becomes process. Assume read.c is an existing file 
 * in your PWD.
 *
 * ANSWER:
 * FDs opened and output at the printf line for each iteration:
 *
 * Initial FDs: 0 (stdin), 1 (stdout), 2 (stderr)
 *
 * Iteration 1:  FDs opened: 0, 1, 2, 3     | Output: FD Number=3
 * Iteration 2:  FDs opened: 0, 1, 2, 3, 4  | Output: FD Number=4
 * Iteration 3:  FDs opened: 0, 1, 2, 3, 4, 5 | Output: FD Number=5
 * Iteration 4:  FDs opened: 0, 1, 2, 3, 4, 5, 6 | Output: FD Number=6
 * Iteration 5:  FDs opened: 0, 1, 2, 3, 4, 5, 6, 7 | Output: FD Number=7
 * Iteration 6:  FDs opened: 0, 1, 2, 3, 4, 5, 6, 7, 8 | Output: FD Number=8
 * Iteration 7:  FDs opened: 0, 1, 2, 3, 4, 5, 6, 7, 8, 9 | Output: FD Number=9
 * Iteration 8:  FDs opened: 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10 | Output: FD Number=10
 * Iteration 9:  FDs opened: 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11 | Output: FD Number=11
 * Iteration 10: FDs opened: 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12 | Output: FD Number=12
 *
 * At the end of the loop (before program exits): 13 FDs total (0-12)
 *
 * Explanation:
 * - Each open() call opens the file "read.c" and returns a new file descriptor
 * - File descriptors are allocated sequentially starting from the lowest available number
 * - Since 0, 1, 2 are already used, first open() returns 3, next returns 4, etc.
 * - The program NEVER closes any file descriptors, so they accumulate
 * - sleep(2) just pauses execution but doesn't affect file descriptors
 * - By the time the program finishes, 13 file descriptors are open (3 standard + 10 files)
 */

#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>

int main(){
    int fd,i;
    for(i=0;i<10;i++){
        fd=open("read.c",O_RDONLY);
        if(fd==-1){
            perror("Open error");
            return 1;
        }
        sleep(2);
        printf("FD Number=%d\n",fd);
    }
    return 0;
}
