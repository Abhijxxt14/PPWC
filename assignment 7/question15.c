/*
 * Question 15:
 * Write the outputs of the given code snippet.
 *
 * ANSWER:
 * 
 * OBSERVATION & OUTPUT:
 * 
 * Initial state: FDs 0 (stdin), 1 (stdout), 2 (stderr)
 * 
 * Execution trace:
 * 
 * 1. fd = open("read.c", O_RDONLY):
 *    Opens read.c for reading
 *    fd = 3
 *    FDs: 0, 1, 2, 3 (read.c)
 * 
 * 2. fd1 = open("read.c", O_RDONLY):
 *    Opens read.c again (separate file descriptor)
 *    fd1 = 4
 *    FDs: 0, 1, 2, 3 (read.c), 4 (read.c)
 * 
 * 3. dup2ret = dup2(fd, 19):
 *    Duplicates fd (FD 3) to FD 19
 *    - FD 19 is not currently open, so no need to close it
 *    - Creates FD 19 as a duplicate of FD 3
 *    - Both FD 3 and FD 19 now point to read.c
 *    - Returns 19 (the target FD number)
 *    dup2ret = 19
 *    FDs: 0, 1, 2, 3 (read.c), 4 (read.c), 19 (read.c)
 * 
 * 4. if(dup2ret == -1):
 *    Check if dup2 failed
 *    dup2ret = 19 (not -1), so condition is false
 *    No error, so perror and return are NOT executed
 * 
 * 5. printf("Dup2 return=%d\n", dup2ret):
 *    Prints the return value of dup2
 *    Output: "Dup2 return=19"
 * 
 * 6. return 0:
 *    Program exits successfully
 * 
 * COMPLETE OUTPUT:
 * Dup2 return=19
 * 
 * FINAL FILE DESCRIPTOR TABLE:
 * FD 0:  stdin (standard input)
 * FD 1:  stdout (standard output)
 * FD 2:  stderr (standard error)
 * FD 3:  read.c (opened first)
 * FD 4:  read.c (opened second)
 * FD 19: read.c (duplicate of FD 3 via dup2)
 * 
 * KEY OBSERVATIONS:
 * 
 * 1. dup2() can create file descriptors at ANY valid FD number (0-1023 typically)
 *    - Not limited to sequential allocation like dup()
 *    - Can "skip" FD numbers (e.g., jump from 4 to 19)
 * 
 * 2. FD 19 is created even though FDs 5-18 don't exist
 *    - This is perfectly valid behavior
 *    - Creates sparse FD table: 0,1,2,3,4,19
 * 
 * 3. Multiple FDs can point to the same file
 *    - FD 3, 4, and 19 all point to read.c
 *    - FD 3 and 19 share the same file offset (linked by dup2)
 *    - FD 4 has independent file offset (opened separately)
 * 
 * 4. dup2() return value
 *    - Returns the second argument (newfd) on success
 *    - Returns -1 on error
 *    - In this case: dup2(3, 19) returns 19
 * 
 * PRACTICAL USE:
 * - Useful for creating FDs at specific numbers for protocol requirements
 * - Shell implementations use this for redirection
 * - Network servers might reserve specific FD numbers
 * - Debugging tools can use known FD numbers for instrumentation
 */

#include <stdio.h>
#include <unistd.h>
#include <fcntl.h>

int main(){
    int fd, fd1, fd2, dup2ret;
    char buf[12];
    
    fd = open("read.c", O_RDONLY);
    fd1 = open("read.c", O_RDONLY);
    dup2ret = dup2(fd, 19);
    
    if(dup2ret == -1){
        perror("dup2 error");
        return 1;
    }
    
    printf("Dup2 return=%d\n", dup2ret);
    
    return 0;
}
