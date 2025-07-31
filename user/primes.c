// primes.c: Write a concurrent version of prime sieve using pipes.

#include "kernel/types.h"
#include "user/user.h"

#define READ 0
#define WRITE 1
#define stdin 0
#define stdout 1
#define STDERR 2
#define MAX_PRIME 35


void sieveProc(int* left){
    close(left[WRITE]); // Close the write end of the pipe
    int prime, temp, pid, right[2];
    if (read(left[READ], &prime, sizeof(int)) <= 0) {
        close(left[READ]);
        exit(0); // Exit if no prime is read
    }
    printf("prime %d\n", prime);
    pipe(right); // Create a new pipe for the next sieve process
    pid = fork();
    if (pid < 0) {
        fprintf(STDERR, "Fork failed\n");
        close(left[READ]);
        close(right[READ]);
        close(right[WRITE]);
        exit(1);
    } else if (pid == 0) { // Child process
        sieveProc(right); // Continue with the next sieve process
        exit(0);
    } else { // Parent process
        close(right[READ]);
        while (read(left[READ], &temp, sizeof(int)) > 0) {
            if (temp % prime != 0) { // If not divisible by the prime
                write(right[WRITE], &temp, sizeof(int)); // Send to next sieve
            }
        }
        close(right[WRITE]);
        wait(0);
        exit(0);
    }
}

void main(int argc, char **argv) {
    int i, start = 2, pid, pipefd[2];
    pipe(pipefd);
    pid = fork();
    if (pid < 0) {
        fprintf(STDERR, "Fork failed\n");
        exit(1);
    } else if (pid == 0) { // Child process
        sieveProc(pipefd);
        exit(0);
    }
    else { // Parent process
        close(pipefd[READ]); // Close the read end of the pipe
        for (i = start; i <= MAX_PRIME; ++i) {
            write(pipefd[WRITE], &i, sizeof(int)); // Send numbers to sieve
        }
        close(pipefd[WRITE]); // Close the write end after sending all numbers
        wait(0); // Wait for the child process to finish
        exit(0);
    }
}