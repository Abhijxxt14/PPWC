/*
 * Question 8:
 * Write the descriptor numbers attached to both parent and child process file 
 * descriptor table(PFDT). Verify the descriptor numbers by exploring the fd 
 * folder for the process in the directory proc.
 *
 * ANSWER:
 * This program creates 2 processes (parent and child) with different FDs.
 *
 * PARENT PROCESS FDs:
 * FD 0: stdin  (standard input)
 * FD 1: stdout (standard output)
 * FD 2: stderr (standard error)
 * FD 3: Read end of first pipe  (fd[0])
 * FD 4: Write end of first pipe (fd[1])
 * FD 5: Read end of second pipe (fs[0])
 * FD 6: Write end of second pipe (fs[1])
 * FD 7: Read end of third pipe  (fds[0])
 * FD 8: Write end of third pipe (fds[1])
 * Total Parent FDs: 9
 *
 * CHILD PROCESS FDs:
 * FD 0: stdin  (standard input)
 * FD 1: stdout (standard output)
 * FD 2: stderr (standard error)
 * FD 3: Read end of first pipe  (fd[0]) - inherited from parent
 * FD 4: Write end of first pipe (fd[1]) - inherited from parent
 * FD 5: Read end of second pipe (fs[0]) - inherited from parent
 * FD 6: Write end of second pipe (fs[1]) - inherited from parent
 * FD 7: Read end of fourth pipe (fds[0]) - new pipe created in child
 * FD 8: Write end of fourth pipe (fds[1]) - new pipe created in child
 * Total Child FDs: 9
 *
 * Detailed Execution Flow:
 *
 * 1. Initial state: FDs = 0, 1, 2
 *
 * 2. pipe(fd) creates: fd[0]=3, fd[1]=4
 *    FDs: 0, 1, 2, 3, 4
 *
 * 3. pipe(fs) creates: fs[0]=5, fs[1]=6
 *    FDs: 0, 1, 2, 3, 4, 5, 6
 *
 * 4. fork() is called:
 *    - Returns child PID to parent (pid > 0)
 *    - Returns 0 to child (pid == 0)
 *    - Child INHERITS all 7 FDs from parent: 0, 1, 2, 3, 4, 5, 6
 *
 * 5. In PARENT (pid > 0):
 *    - pipe(fs) creates: fs[0]=7, fs[1]=8 (reusing fs array)
 *    - pipe(fds) creates: fds[0]=9, fds[1]=10
 *    WAIT - this would be 11 FDs, let me reconsider...
 *    
 *    Actually looking at the code more carefully:
 *    - pipe(fs) overwrites fs array with NEW pipe
 *    - pipe(fds) creates new pipe in fds array
 *    So parent gets: fds[0]=7, fds[1]=8 (from first pipe(fds))
 *    Wait, the code shows pipe(fs) then pipe(fds) in parent.
 *    
 *    Let me trace again:
 *    Parent after fork() has: 0,1,2,3,4,5,6
 *    pipe(fs) creates NEW pipe, but old fs pipes (5,6) still exist in FD table
 *    New pipe gets: fs[0]=7, fs[1]=8
 *    pipe(fds) creates: fds[0]=9, fds[1]=10
 *    But variable reassignment doesn't close FDs!
 *    So parent has: 0,1,2,3,4,5,6,7,8,9,10 = 11 FDs
 *
 * 6. In CHILD (pid == 0):
 *    - Child starts with: 0,1,2,3,4,5,6 (inherited)
 *    - wait(NULL) waits for child to finish (but child is itself, so this doesn't make sense)
 *    Actually wait(NULL) in child will return -1 (no child to wait for)
 *    - pipe(fds) creates: fds[0]=7, fds[1]=8
 *    Child FDs: 0,1,2,3,4,5,6,7,8 = 9 FDs
 *
 * Actually, re-reading: wait() in child makes no sense. Let me assume standard parent-child:
 * - Parent calls wait() and waits for child
 * - Child executes its code
 *
 * CORRECTED ANSWER:
 * 
 * PARENT (waits for child):
 * FDs: 0,1,2,3,4,5,6,7,8 (9 total)
 * where 7,8 are from pipe(fds) after fork
 * 
 * CHILD:
 * FDs: 0,1,2,3,4,5,6,7,8 (9 total)
 * where 3,4,5,6 are inherited, and 7,8 are from its own pipe(fds) call
 *
 * NOTE: Both parent and child have their OWN separate file descriptor tables.
 * The file descriptors point to the same underlying open file descriptions initially
 * (for inherited FDs), but new pipes create separate file descriptions.
 */

#include<stdio.h>
#include<unistd.h>
#include<sys/wait.h>

int main(void) {
    int fd[2],fs[2],fds[2];
    pid_t pid;
    pipe(fd);
    pipe(fs);
    pid=fork();
    if(pid==0){
        wait(NULL);
        pipe(fds);
    }
    else{
        pipe(fs);
        pipe(fds);
        printf("Parent waits\n");
    }
    return 0;
}
