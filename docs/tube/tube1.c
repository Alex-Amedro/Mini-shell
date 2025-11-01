#include <stdio.h>
#include <stdlib.h>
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
        close(p[1]);
        char buf[TailleBuf];
        if ((read(p[0], buf, sizeof(buf))) < 0) {
            perror("read");
            exit(EXIT_FAILURE);
        }
        int valeur = buf[0];
        printf("L'entier est : %d\n", valeur);
        close(p[0]);
    } else {
        close(p[0]);
        int entier = 1;
        if (write(p[1], &entier, sizeof(entier)) < 0) {
            perror("write");
            exit(EXIT_FAILURE);
        }
        close(p[1]);
    }

    return 0;
}