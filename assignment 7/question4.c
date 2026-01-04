/*
 * Question 4:
 * Check the directory: $ls /proc/PID/fd to find the number of FDs the following 
 * program generates when it becomes process. Assume read.c is an existing file 
 * in your PWD.
 *
 * ANSWER:
 * FDs opened and output at the printf line:
 *
 * Initial FDs: 0 (stdin), 1 (stdout), 2 (stderr)
 *
 * The program opens "read.c" 10 times but only prints even-numbered FDs:
 *
 * Iteration 0:  fd=3 opened   | Not printed (odd)  | Total FDs: 0,1,2,3
 * Iteration 1:  fd=4 opened   | Output: "4.."      | Total FDs: 0,1,2,3,4
 * Iteration 2:  fd=5 opened   | Not printed (odd)  | Total FDs: 0,1,2,3,4,5
 * Iteration 3:  fd=6 opened   | Output: "6.."      | Total FDs: 0,1,2,3,4,5,6
 * Iteration 4:  fd=7 opened   | Not printed (odd)  | Total FDs: 0,1,2,3,4,5,6,7
 * Iteration 5:  fd=8 opened   | Output: "8.."      | Total FDs: 0,1,2,3,4,5,6,7,8
 * Iteration 6:  fd=9 opened   | Not printed (odd)  | Total FDs: 0,1,2,3,4,5,6,7,8,9
 * Iteration 7:  fd=10 opened  | Output: "10.."     | Total FDs: 0,1,2,3,4,5,6,7,8,9,10
 * Iteration 8:  fd=11 opened  | Not printed (odd)  | Total FDs: 0,1,2,3,4,5,6,7,8,9,10,11
 * Iteration 9:  fd=12 opened  | Output: "12.."     | Total FDs: 0,1,2,3,4,5,6,7,8,9,10,11,12
 *
 * After loop completes (before sleep): 13 FDs total (0-12)
 * After sleep(2) completes: 13 FDs total (0-12)
 *
 * Output printed: 4.., 6.., 8.., 10.., 12..
 *
 * Explanation:
 * - Process starts with 3 standard file descriptors (0, 1, 2)
 * - Loop opens "read.c" 10 times, creating FDs 3 through 12
 * - Each open() call returns the lowest available FD number
 * - The if(fd%2==0) condition checks if FD number is even
 * - Only even-numbered FDs (4, 6, 8, 10, 12) are printed
 * - No file descriptors are closed, so all 10 opened files remain open
 * - Total at program end: 13 FDs (3 standard + 10 file opens)
 */

#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>

int main(){
    int fd,i;
    for(i=0;i<10;i++){
        fd=open("read.c",O_RDONLY);
        if(fd%2==0)
            printf("%d..\n",fd);
    }
    sleep(2);
    return 0;
}
