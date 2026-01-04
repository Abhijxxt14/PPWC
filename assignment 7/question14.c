/*
 * Question 14:
 * Find the duplicate descriptors for the standard descriptors 0, 1, 2 after 
 * program becomes process. Also write the outputs of the given code snippet.
 *
 * ANSWER:
 * 
 * OBSERVATION & OUTPUT:
 * 
 * Initial state: FDs 0 (stdin), 1 (stdout), 2 (stderr)
 * 
 * int fd = dup(0):
 *   Duplicates stdin (FD 0) to lowest available FD
 *   fd = 3 (duplicate of stdin)
 *   FDs: 0 (stdin), 1 (stdout), 2 (stderr), 3 (stdin duplicate)
 * 
 * printf("%d\n", fd):
 *   Output: "3"
 * 
 * First loop: for(i=0; i<10; i++)
 *   This creates 10 duplicates alternating between stdout and stderr:
 * 
 *   i=0 (even): fds[0] = dup(1) = 4 (duplicate of stdout)
 *   i=1 (odd):  fds[1] = dup(2) = 5 (duplicate of stderr)
 *   i=2 (even): fds[2] = dup(1) = 6 (duplicate of stdout)
 *   i=3 (odd):  fds[3] = dup(2) = 7 (duplicate of stderr)
 *   i=4 (even): fds[4] = dup(1) = 8 (duplicate of stdout)
 *   i=5 (odd):  fds[5] = dup(2) = 9 (duplicate of stderr)
 *   i=6 (even): fds[6] = dup(1) = 10 (duplicate of stdout)
 *   i=7 (odd):  fds[7] = dup(2) = 11 (duplicate of stderr)
 *   i=8 (even): fds[8] = dup(1) = 12 (duplicate of stdout)
 *   i=9 (odd):  fds[9] = dup(2) = 13 (duplicate of stderr)
 * 
 * After first loop:
 *   FDs: 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13 (14 total FDs)
 * 
 * Second loop: for(i=0; i<10; i++)
 *   Prints the values stored in fds[i] array:
 * 
 * Output:
 *   %d\n for each fds[i]:
 *   4
 *   5
 *   6
 *   7
 *   8
 *   9
 *   10
 *   11
 *   12
 *   13
 * 
 * while(1):
 *   Infinite loop - program hangs here
 * 
 * COMPLETE OUTPUT:
 * 3
 * 4
 * 5
 * 6
 * 7
 * 8
 * 9
 * 10
 * 11
 * 12
 * 13
 * [Program continues running infinitely]
 * 
 * DUPLICATE DESCRIPTORS SUMMARY:
 * 
 * Standard Descriptor 0 (stdin) - Duplicates:
 *   - FD 3 (created by fd = dup(0))
 * 
 * Standard Descriptor 1 (stdout) - Duplicates:
 *   - FD 4 (fds[0])
 *   - FD 6 (fds[2])
 *   - FD 8 (fds[4])
 *   - FD 10 (fds[6])
 *   - FD 12 (fds[8])
 *   Total: 5 duplicates of stdout
 * 
 * Standard Descriptor 2 (stderr) - Duplicates:
 *   - FD 5 (fds[1])
 *   - FD 7 (fds[3])
 *   - FD 9 (fds[5])
 *   - FD 11 (fds[7])
 *   - FD 13 (fds[9])
 *   Total: 5 duplicates of stderr
 * 
 * TOTAL FILE DESCRIPTORS: 14
 * - 3 original standard descriptors (0, 1, 2)
 * - 1 duplicate of stdin (3)
 * - 5 duplicates of stdout (4, 6, 8, 10, 12)
 * - 5 duplicates of stderr (5, 7, 9, 11, 13)
 * 
 * VERIFICATION USING /proc/PID/fd:
 * Since the program has while(1) infinite loop, you can check:
 * 1. Run the program in background or in another terminal
 * 2. Note the PID or use: ps aux | grep a.out
 * 3. Run: ls -l /proc/PID/fd
 * 4. You'll see all 14 file descriptors pointing to their respective devices
 */

#include <stdio.h>
#include <unistd.h>

int main(){
    int i, fds[10];
    
    int fd = dup(0);
    printf("%d\n", fd);
    
    for(i=0; i<10; i++){
        if(i%2==0)
            fds[i] = dup(1);
        else
            fds[i] = dup(2);
    }
    
    for(i=0; i<10; i++){
        printf("%d\n", fds[i]);
    }
    
    while(1);
    
    return 0;
}
