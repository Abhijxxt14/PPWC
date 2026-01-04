/*
 * Question 12:
 * dup() and dup2() are used to duplicate the file descriptor table of any process.
 * dup() is taking one argument and duplicate that file descriptor in first vacant 
 * descriptor of the table, where as dup2() is taking two arguments and coping the 
 * first descriptor in the second argument. Check the output of the following program 
 * and follow the instruction given in comment line to observe fd table of the 
 * corresponding process.
 *
 * ANSWER:
 * This program demonstrates file descriptor duplication using dup() and dup2().
 *
 * EXECUTION TRACE:
 *
 * STEP 1: Initial state
 * FDs: 0 (stdin), 1 (stdout), 2 (stderr)
 *
 * STEP 2: After printf("PID=%ld\n", (long)getpid());
 * Output: "PID=<process_id>"
 * FDs: 0, 1, 2
 *
 * STEP 3: After fd1=open("myfile.txt", O_RDONLY);
 * fd1 = 3 (first available FD after 0, 1, 2)
 * FDs: 0 (stdin), 1 (stdout), 2 (stderr), 3 (myfile.txt - read only)
 *
 * STEP 4: After close(2);
 * Closes stderr (FD 2)
 * FDs: 0 (stdin), 1 (stdout), 3 (myfile.txt)
 * Note: Any stderr output after this will fail
 *
 * STEP 5: After dup(fd1);
 * dup(fd1) duplicates FD 3 into the LOWEST available FD, which is 2
 * Now FD 2 points to myfile.txt (just like FD 3)
 * FDs: 0 (stdin), 1 (stdout), 2 (myfile.txt - duplicate of fd1), 3 (myfile.txt)
 * Output: "Donot enter anything:\n"
 * At this point: ls -l /proc/PID/fd would show:
 *   0 -> /dev/pts/X (stdin)
 *   1 -> /dev/pts/X (stdout)
 *   2 -> myfile.txt
 *   3 -> myfile.txt
 *
 * STEP 6: After dup2(fd1, fd2);
 * NOTE: fd2 is uninitialized! This causes undefined behavior.
 * If fd2 had been initialized (e.g., fd2=1), then:
 * dup2(fd1, fd2) would close fd2 and make it a duplicate of fd1
 * Example: dup2(3, 1) would close stdout and make FD 1 point to myfile.txt
 *
 * CORRECTED BEHAVIOR (if fd2 was initialized to 1):
 * After dup2(fd1, 1):
 * FDs: 0 (stdin), 1 (myfile.txt - duplicate of fd1), 2 (myfile.txt), 3 (myfile.txt)
 * Any printf after this would write to myfile.txt instead of stdout!
 *
 * KEY DIFFERENCES:
 * 
 * dup(oldfd):
 * - Takes 1 argument
 * - Returns lowest available file descriptor
 * - New FD is a duplicate of oldfd (points to same file)
 * - Does not close any FDs
 * 
 * dup2(oldfd, newfd):
 * - Takes 2 arguments
 * - If newfd is open, it is closed first
 * - Makes newfd a duplicate of oldfd
 * - Returns newfd on success
 * - Allows you to specify which FD to use
 *
 * PRACTICAL USE CASES:
 * - Redirecting stdout/stderr to files
 * - Saving and restoring file descriptors
 * - Implementing shell redirections (>, <, >>)
 * - Creating pipes with specific FD numbers
 *
 * INTERACTIVE TESTING:
 * To observe FDs during execution:
 * 1. Compile and run the program
 * 2. Note the PID from output
 * 3. In another terminal: ls -l /proc/PID/fd
 * 4. Press Enter in the original program to continue
 * 5. Check FDs again after each scanf pause
 */

#include <stdio.h>
#include <unistd.h>
#include <fcntl.h>

int main()
{
    int fd1, fd2, n;
    
    // Print process ID for monitoring
    printf("PID=%ld\n", (long)getpid());
    
    // Open myfile.txt for reading (gets FD 3)
    fd1 = open("myfile.txt", O_RDONLY);
    
    // Close stderr (FD 2) to make it available
    close(2);
    
    printf("Donot enter anything:\\n");
    scanf("%d", &n);
    
    /*
     * Open a new terminal and type ls /proc/PID/fd before taking
     * the input. The active fds of the process will be shown.
     * Expected FDs: 0, 1, 3
     */
    
    // Duplicate fd1 (FD 3) to lowest available FD (which is 2)
    dup(fd1);
    
    printf("Donot enter anything:\\n");
    scanf("%d", &n);
    
    /*
     * Open a new terminal and type ls /proc/PID/fd before taking
     * the input. The active fds of the process will be shown.
     * Expected FDs: 0, 1, 2 (points to myfile.txt), 3 (points to myfile.txt)
     */
    
    // NOTE: fd2 is uninitialized - this line has undefined behavior!
    // To fix, should initialize: fd2 = 1; (or another FD number)
    dup2(fd1, fd2);
    
    printf("Donot enter anything:\\n");
    scanf("%d", &n);
    
    /*
     * Open a new terminal and type ls /proc/PID/fd before taking
     * the input. The active fds of the process will be shown.
     * Results depend on uninitialized value of fd2 (UNDEFINED BEHAVIOR)
     */
    
    return 0;
}
