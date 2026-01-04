/*
 * Question 9:
 * Write the descriptor numbers attached to both parent and child process file 
 * descriptor table(PFDT). Verify the descriptor numbers by exploring the fd 
 * folder for the process in the directory proc.
 *
 * ANSWER:
 * This program creates 2 processes (parent and child) that share some FDs.
 *
 * INITIAL STATE (before fork):
 * FD 0: stdin  (standard input)
 * FD 1: stdout (standard output)
 * FD 2: stderr (standard error)
 * FD 3: Read end of pipe  (fd[0])
 * FD 4: Write end of pipe (fd[1])
 * Total: 5 FDs
 *
 * AFTER fork():
 * 
 * PARENT PROCESS FDs:
 * FD 0: stdin  (standard input)
 * FD 1: stdout (standard output)
 * FD 2: stderr (standard error)
 * FD 3: Read end of first pipe  (fd[0])
 * FD 4: Write end of first pipe (fd[1])
 * FD 5: Read end of second pipe  (fs[0]) - created after fork
 * FD 6: Write end of second pipe (fs[1]) - created after fork
 * FD 7: Read end of third pipe  (fds[0]) - created after fork
 * FD 8: Write end of third pipe (fds[1]) - created after fork
 * Total Parent FDs: 9
 *
 * CHILD PROCESS FDs:
 * FD 0: stdin  (standard input)
 * FD 1: stdout (standard output)
 * FD 2: stderr (standard error)
 * FD 3: Read end of pipe  (fd[0]) - inherited from parent
 * FD 4: Write end of pipe (fd[1]) - inherited from parent
 * Total Child FDs: 5
 *
 * Detailed Execution Flow:
 *
 * 1. Program starts: FDs = 0, 1, 2
 *
 * 2. pipe(fd) creates first pipe: fd[0]=3, fd[1]=4
 *    FDs: 0, 1, 2, 3, 4
 *
 * 3. pid = fork() creates two processes:
 *    - Both processes have FDs: 0, 1, 2, 3, 4 (child inherits all)
 *    - Parent gets child's PID (pid > 0)
 *    - Child gets 0 (pid == 0)
 *
 * 4. CHILD PROCESS (pid == 0):
 *    - Executes: pipe(fs) creates fs[0]=5, fs[1]=6
 *    WAIT - let me re-read the code...
 *    
 *    Looking at the code again:
 *    if(pid!=0){  // This is PARENT (pid is child's PID, not 0)
 *        pipe(fs);
 *        pipe(fds);
 *    }
 *    else{  // This is CHILD (pid == 0)
 *        wait(NULL);  // Child waits (this will fail as child has no children)
 *        printf("Parent waits\n");
 *    }
 *    
 *    So PARENT creates two more pipes, CHILD just waits and prints.
 *
 * CORRECTED ANSWER:
 *
 * PARENT PROCESS (pid != 0):
 * FD 0: stdin
 * FD 1: stdout
 * FD 2: stderr
 * FD 3: Read end of first pipe (fd[0])
 * FD 4: Write end of first pipe (fd[1])
 * FD 5: Read end of second pipe (fs[0])
 * FD 6: Write end of second pipe (fs[1])
 * FD 7: Read end of third pipe (fds[0])
 * FD 8: Write end of third pipe (fds[1])
 * Total: 9 FDs
 *
 * CHILD PROCESS (pid == 0):
 * FD 0: stdin
 * FD 1: stdout
 * FD 2: stderr
 * FD 3: Read end of pipe (fd[0]) - inherited
 * FD 4: Write end of pipe (fd[1]) - inherited
 * Total: 5 FDs
 *
 * Explanation:
 * - pipe(fd) creates a pipe before fork()
 * - fork() duplicates the process, child inherits all FDs
 * - Parent (pid != 0) creates two more pipes: fs and fds
 * - Child (pid == 0) only has the original inherited FDs
 * - wait(NULL) in child returns -1 (no child processes to wait for)
 * - The printf message "Parent waits\n" is misleading - it's in child code
 *
 * Note: File descriptors 3 and 4 in both processes refer to the SAME pipe,
 * allowing potential communication between parent and child.
 */

#include<stdio.h>
#include<unistd.h>
#include<sys/wait.h>

int main(void){
    int fd[2],fs[2],fds[2];
    pipe(fd);
    pid_t pid=fork();
    if(pid!=0){
        pipe(fs);
        pipe(fds);
    }
    else{
        wait(NULL);
        printf("Parent waits\n");
    }
    return 0;
}
