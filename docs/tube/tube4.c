//
// Created by fret on 19/05/25.
//
//
// Created by fret on 14/05/25.
//
#include <stdio.h>
#include <stdlib.h>
#include <strings.h>
#include <unistd.h>
#include <sys/wait.h>

int main(int argc, char **argv) {
    int TailleBuf = 512;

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

    if (pid == 0) {
        sleep(10);
        close(p[1]);
        int buf[TailleBuf];

        while ( read(p[0], buf, sizeof(int)) > 0) {
            printf("%d\n", buf[0]);
            bzero(buf, sizeof(int));
        }

        close(p[0]);
        printf("sortie de boucle\n");
        exit(EXIT_SUCCESS);
    }
    else {
        close(p[0]);

        for (int i = 0; i < 10; i++) {
            if (write(p[1], &i, sizeof(i)) < 0) {
                perror("write");
                exit(EXIT_FAILURE);
            }
        }
        close(p[1]);

        wait(NULL);
    }

    return 0;
}