/*
 * Question 5:
 * Study the use of read() and write() system calls for unformatted I/O.
 *
 * ANSWER:
 * This program reads exactly 8 bytes from stdin and writes exactly 8 bytes to stdout.
 * It demonstrates unformatted (raw) I/O using read() and write() system calls.
 *
 * BLKSIZE = 8 bytes (fixed block size)
 *
 * Observed output for each input:
 *
 * (a) Input: "STUDENT\n" [Exactly 8 bytes including enter]
 *     Output: "STUDENT\n" (all 8 bytes written exactly as read)
 *
 * (b) Input: "STUDENTS\n" [Exactly 9 bytes including enter]
 *     Output: "STUDENTS" (only first 8 bytes, newline not included)
 *
 * (c) Input: "STUDENTSpwd\n" [More than 8 bytes]
 *     Output: "STUDENTS" (only first 8 bytes)
 *
 * (d) Input: "STUDENTSpwd:who\n" [More than 8 bytes]
 *     Output: "STUDENTS" (only first 8 bytes)
 *
 * (e) Input: "STUDENTSecho $$\n" [More than 8 bytes]
 *     Output: "STUDENTS" (only first 8 bytes)
 *
 * (f) Input: "STUDENTSBETCH\n" [More than 8 bytes]
 *     Output: "STUDENTS" (only first 8 bytes)
 *
 * (g) Input: "studentsecho "USP IS TO PRACTICE"\n" [More than 8 bytes]
 *     Output: "students" (only first 8 bytes)
 *
 * (h) Input: "STUD\n" [Less than 8 bytes]
 *     Output: "STUD\n???" (5 bytes + 3 garbage/uninitialized bytes from buffer)
 *
 * Explanation:
 * - read(STDIN_FILENO, buf, BLKSIZE) reads EXACTLY 8 bytes from standard input
 * - write(STDOUT_FILENO, buf, BLKSIZE) writes EXACTLY 8 bytes to standard output
 * - Unlike formatted I/O (scanf/printf), read/write are unformatted and work with 
 *   fixed-size blocks without any string termination or formatting
 * - If input is less than 8 bytes, buffer contains uninitialized data (garbage)
 * - If input is more than 8 bytes, only first 8 bytes are processed
 * - No null termination is added; raw bytes are copied as-is
 *
 * File Descriptors used:
 * - STDIN_FILENO (0): Standard input
 * - STDOUT_FILENO (1): Standard output
 * - STDERR (2): Standard error (not used but always open)
 * Total FDs: 3
 */

#include <unistd.h>

#define BLKSIZE 8

int main(void){
    char buf[BLKSIZE];
    read(STDIN_FILENO, buf, BLKSIZE);
    write(STDOUT_FILENO, buf, BLKSIZE);
    return 0;
}
