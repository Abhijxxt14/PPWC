/*
 * Question 13:
 * Predict the output and check the descriptors in the process's fd directory 
 * using the command ls /proc/PID/fd. Write a conclusion about the execution 
 * style of the dup2() in contrast with dup().
 *
 * ANSWER:
 * 
 * OBSERVATION & OUTPUT:
 * 
 * Initial state: FDs 0, 1, 2
 * 
 * After fd=open("read.c", O_RDONLY):
 *   fd = 3
 *   FDs: 0, 1, 2, 3 (read.c)
 * 
 * After fd1=open("read.c", O_RDONLY):
 *   fd1 = 4
 *   FDs: 0, 1, 2, 3 (read.c), 4 (read.c)
 * 
 * After fd2=open("select.c", O_RDONLY):
 *   fd2 = 5
 *   FDs: 0, 1, 2, 3 (read.c), 4 (read.c), 5 (select.c)
 * 
 * After close(fd1):
 *   Closes FD 4
 *   FDs: 0, 1, 2, 3 (read.c), 5 (select.c)
 * 
 * After dup2ret=dup2(fd, fd2):
 *   dup2(3, 5) - duplicates fd (3) to fd2 (5)
 *   - First closes FD 5 (select.c is closed)
 *   - Then makes FD 5 a duplicate of FD 3
 *   - Both FD 3 and FD 5 now point to read.c
 *   - Returns 5 (the new FD number)
 *   dup2ret = 5
 *   FDs: 0, 1, 2, 3 (read.c), 5 (read.c)
 * 
 * Error check: if(dup2ret==-1)
 *   dup2ret = 5 (not -1), so no error
 * 
 * Output printed:
 *   printf("Value of fd2=%d\n", fd2);     → "Value of fd2=5"
 *   printf("Dup2_return=%d\n", dup2ret);  → "Dup2_return=5"
 * 
 * At scanf("%d", &fd):
 *   Program waits for input
 *   At this point: ls -l /proc/PID/fd shows:
 *   0 -> /dev/pts/X (stdin)
 *   1 -> /dev/pts/X (stdout)
 *   2 -> /dev/pts/X (stderr)
 *   3 -> read.c
 *   5 -> read.c
 * 
 * CONCLUSION - dup2() vs dup():
 * 
 * dup():
 * - Takes ONE argument: dup(oldfd)
 * - Duplicates oldfd to the LOWEST AVAILABLE file descriptor
 * - You have NO CONTROL over which FD number is used
 * - Does not close any existing FDs
 * - Returns the new FD number or -1 on error
 * - Example: dup(3) might return 4, 5, 6, etc. depending on availability
 * 
 * dup2():
 * - Takes TWO arguments: dup2(oldfd, newfd)
 * - Duplicates oldfd to a SPECIFIC file descriptor (newfd)
 * - You have FULL CONTROL over which FD number to use
 * - If newfd is already open, it is CLOSED FIRST automatically
 * - Then newfd becomes a duplicate of oldfd
 * - Returns newfd on success, -1 on error
 * - If oldfd == newfd, does nothing and returns newfd
 * - Example: dup2(3, 5) always makes FD 5 a duplicate of FD 3
 * 
 * KEY DIFFERENCE:
 * dup() = "duplicate to next available slot" (automatic allocation)
 * dup2() = "duplicate to this specific slot" (manual allocation)
 * 
 * PRACTICAL IMPLICATIONS:
 * - Use dup() when you just need a duplicate and don't care about the FD number
 * - Use dup2() when you need to redirect to a specific FD (like stdout/stderr)
 * - dup2() is preferred for shell redirections and precise FD management
 * - dup2() automatically closes the target FD, preventing leaks
 */

#include <stdio.h>
#include <unistd.h>
#include <fcntl.h>

int main(){
    int fd, fd1, fd2, fd3, dup2ret;
    char buf[12];
    
    printf("PID=%ld\n", (long)getpid());
    
    fd = open("read.c", O_RDONLY);
    fd1 = open("read.c", O_RDONLY);
    fd2 = open("select.c", O_RDONLY);
    
    close(fd1);
    
    dup2ret = dup2(fd, fd2);
    
    if(dup2ret == -1){
        perror("dup2 error");
        return 1;
    }
    
    printf("Value of fd2=%d\n", fd2);
    printf("Dup2_return=%d\n", dup2ret);
    scanf("%d", &fd);
    
    return 0;
}
