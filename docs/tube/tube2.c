//
// Created by fret on 14/05/25.
//
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main(int argc, char **argv) {

    int p[2];
    if (pipe(p) < 0) {
        perror("pipe");
        exit(EXIT_FAILURE);
    }

    pid_t pid = fork();
    if (pid < 0) {
        perror("fork");
        exit(EXIT_FAILURE);
    }
    else if (pid == 0) {
        close(p[1]);
        int bufSortie;
        if (read(p[0], &bufSortie, sizeof(int)) < 0) {
            perror("read");
            exit(EXIT_FAILURE);
        }

        printf("L'entier est %d\n", bufSortie);
        close(p[0]);
    }
    else {
        close(p[0]);
        int bufEntree = 15;
        if (write(p[1], &bufEntree, sizeof(int)) < 0) {
            perror("write");
            exit(EXIT_FAILURE);
        }

        close(p[1]);
        wait(NULL);
    }

    return 0;
}