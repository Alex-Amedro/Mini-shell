#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
//
// Created by fret on 30/04/25.
//
void copier(int argc, char **argv) {
    int src;
    int dst;
    char tampon[1024];
    int Taille_tampon = 1024;
    int lus;

    if (argc != 3) {
        perror("Nombre d'argument incorrect.");
        exit(EXIT_FAILURE);
    }


    if ((src = open(argv[1], O_RDONLY)) < 0) {
        perror("Erreur ouverture du fichier source");
        exit(EXIT_FAILURE);
    }
    if ((dst = open(argv[2], O_WRONLY )) < 0) {
        perror("Erreur ouverture du fichier destination");
        close(src);
        exit(EXIT_FAILURE);
    }
    while ((lus = read(src, tampon, Taille_tampon)) > 0) {
        if (write(dst, tampon, lus) < 0) {
            perror("Erreur d'écriture");
            close(src);
            close(dst);
            exit(EXIT_FAILURE);
        }
    }

    if (lus < 0) {
        perror("Erreur de lecture");
        close(src);
        close(dst);
        exit(EXIT_FAILURE);
    }
    if (close(src) < 0) {
        perror("close de source");
        exit(EXIT_FAILURE);
    }
    if (close(dst) < 0) {
        perror("close de destination");
        exit(EXIT_FAILURE);
    }
}