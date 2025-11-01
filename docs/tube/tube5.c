//
// Created by fret on 19/05/25.
//
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <sys/wait.h>

#define N 256

void sig_handler(int sig) {
    printf("Signal reçu\n");
}

int main(int argc, char **argv) {


    int p[2];
    if (pipe(p) < 0) {
        perror("pipe");
        exit(EXIT_FAILURE);
    }

    if (signal(SIGUSR1, sig_handler) == SIG_ERR) {
        perror("signal");
        exit(EXIT_FAILURE);
    }

    pid_t pid = fork();
    if (pid < 0) {
        perror("fork");
        exit(EXIT_FAILURE);
    }

    if (pid == 0) {
        close(p[1]);

        pause();

        char buffer[10*N];
        int total_lu = 0;
        int n;

        while (total_lu < 10*N) {
            n = read(p[0], buffer + total_lu, 10*N - total_lu);
            if (n <= 0) {
                break;
            }
            total_lu += n;
        }

        close(p[0]);
        exit(EXIT_SUCCESS);
    }
    else {
        close(p[0]);

        char tableau[N];

        for (int i = 0; i < N; i++) {
            tableau[i] = 'A' + (i % 26);
        }
        int ecrits;
        while (1) {
            ecrits = write(p[1], tableau, N);
            sleep(1);
        }

        close(p[1]);
        wait(NULL);
    }

    return 0;
}