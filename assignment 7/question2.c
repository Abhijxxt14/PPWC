/*
 * Question 2:
 * State the number of FDs will be opened for each of the process
 *
 * ANSWER:
 * This program creates 4 processes total through two fork() calls.
 * Each process will have 3 file descriptors.
 *
 * Process breakdown:
 * - Original Parent Process:    FDs: 0, 1, 2
 * - First Child Process:        FDs: 0, 1, 2
 * - Second Child of Parent:     FDs: 0, 1, 2
 * - Child of First Child:       FDs: 0, 1, 2
 *
 * Total number of processes: 4
 * FDs for each process: 3 (0: stdin, 1: stdout, 2: stderr)
 *
 * Explanation:
 * - Initial process has FDs 0, 1, 2
 * - First fork() creates 2 processes (parent + 1 child), each with FDs 0, 1, 2
 * - Second fork() is executed by BOTH processes from first fork()
 *   This creates 2 more processes, resulting in 4 total processes
 * - fork() duplicates file descriptors to child process
 * - Each process independently prints "hello\n" using stderr (FD 2)
 * - Result: 4 instances of "hello" printed
 */

int main(void){
    fork();
    fork();
    fprintf(stderr,"hello\n");
    return 0;
}
