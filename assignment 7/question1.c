/*
 * Question 1:
 * Determine the number of file descriptors (fds) will be opened for the program 
 * that becomes process. Write their fd numbers.
 *
 * ANSWER:
 * When this program becomes a process, it will have 3 file descriptors opened:
 * 
 * FD 0: stdin  (standard input)
 * FD 1: stdout (standard output)
 * FD 2: stderr (standard error)
 * 
 * Total FDs: 3 (FD numbers: 0, 1, 2)
 * 
 * Explanation:
 * - Every process automatically gets these 3 standard file descriptors when it starts
 * - fprintf(stderr, ...) uses FD 2 (stderr) but doesn't open any new file descriptors
 * - No other files are opened in this program
 * - The infinite loop while(1) doesn't affect the number of file descriptors
 */

int main(void) {
    fprintf(stderr, "ITER\n");
    while(1);
    return 0;
}
