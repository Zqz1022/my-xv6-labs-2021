//pingpong: Write a program that uses UNIX system calls to ''ping-pong'' a byte between two processes over a pair of pipes, one for each direction.

#include "kernel/types.h"
#include "user/user.h"

int main(int argc, char **argv) {
    int p1[2], p2[2], pid;
    char buf1[64], buf2[64];

    pipe(p1);
    pipe(p2);
    pid = fork();

    if(pid < 0) {
        fprintf(2, "Fork failed\n");
        exit(1);
    }
    else if (pid == 0) {// Child process
        close(p1[1]);  // Close unused write end of p1
        close(p2[0]);  // Close unused read end of p2

        read(p1[0], buf1, sizeof(buf1));
        close(p1[0]);  // Close read end after reading
        printf("%d: received %s\n", getpid(), buf1[0]);

        write(p2[1], "pong", 4); // Send "pong" back to parent
        close(p2[1]);

        exit(0);
    } else {// Parent process
        close(p1[0]);  // Close unused read end of p1
        close(p2[1]);  // Close unused write end of p2

        // Send "ping" to the child
        write(p1[1], "ping", 4);
        close(p1[1]);  // Close write end after sending

        // Read the response from the child
        read(p2[0], buf2, sizeof(buf2));
        close(p2[0]);
        printf("%d: received %s\n", getpid(), buf2);

        exit(0);
    }
}