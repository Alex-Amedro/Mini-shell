//
// Created by fret on 21/05/25.
//
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <string.h>

#define PAGE_SIZE 4096
#define FILE_SIZE (3 * PAGE_SIZE)

int main() {
    int fd;
    char *map_parent;
    pid_t pid;

    // Création du fichier tempo contenant trois pages de caractères 'a'
    fd = open("tempo", O_RDWR | O_CREAT | O_TRUNC, 0644);
    if (fd == -1) {
        perror("Erreur à l'ouverture du fichier");
        exit(EXIT_FAILURE);
    }

    // Allocation de la taille du fichier
    if (ftruncate(fd, FILE_SIZE) == -1) {
        perror("Erreur ftruncate");
        close(fd);
        exit(EXIT_FAILURE);
    }

    // Remplissage du fichier avec des 'a'
    char buffer[PAGE_SIZE];
    memset(buffer, 'a', PAGE_SIZE);
    for (int i = 0; i < 3; i++) {
        if (write(fd, buffer, PAGE_SIZE) != PAGE_SIZE) {
            perror("Erreur d'écriture");
            close(fd);
            exit(EXIT_FAILURE);
        }
    }

    // Création du processus fils
    pid = fork();

    if (pid < 0) {
        // Erreur fork
        perror("Erreur fork");
        close(fd);
        exit(EXIT_FAILURE);
    } else if (pid == 0) {
        // Code du processus fils
        // Couplage du segment en mode privé (MAP_PRIVATE)
        char *map_child = mmap(NULL, FILE_SIZE, PROT_READ | PROT_WRITE, MAP_PRIVATE, fd, 0);
        if (map_child == MAP_FAILED) {
            perror("Erreur mmap dans le fils");
            close(fd);
            exit(EXIT_FAILURE);
        }

        // Affiche le premier caractère de la page 1
        printf("Fils - Premier caractère de la page 1: %c\n", map_child[PAGE_SIZE]);

        // Attente de 4 secondes
        sleep(4);

        // Affiche le premier caractère de chacune des pages 1, 2 et 3
        printf("Fils - Premier caractère page 1: %c\n", map_child[PAGE_SIZE]);
        printf("Fils - Premier caractère page 2: %c\n", map_child[2 * PAGE_SIZE]);
        printf("Fils - Premier caractère page 3: %c\n", map_child[0]);

        // Remplit la page 2 de caractères 'd'
        memset(map_child + 2 * PAGE_SIZE, 'd', PAGE_SIZE);

        // Attente de 8 secondes
        sleep(8);

        // Affiche à nouveau le premier caractère de chacune des pages
        printf("Fils - Premier caractère page 1: %c\n", map_child[PAGE_SIZE]);
        printf("Fils - Premier caractère page 2: %c\n", map_child[2 * PAGE_SIZE]);
        printf("Fils - Premier caractère page 3: %c\n", map_child[0]);

        // Découplage du segment
        munmap(map_child, FILE_SIZE);
        close(fd);
        exit(EXIT_SUCCESS);
    } else {
        // Code du processus père
        // Couplage du segment en mode partagé (MAP_SHARED)
        map_parent = mmap(NULL, FILE_SIZE, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
        if (map_parent == MAP_FAILED) {
            perror("Erreur mmap dans le père");
            close(fd);
            exit(EXIT_FAILURE);
        }

        // Attente de 2 secondes
        sleep(2);

        // Remplit les pages 1 et 2 de caractères 'b'
        memset(map_parent + PAGE_SIZE, 'b', 2 * PAGE_SIZE);

        // Attente de 6 secondes
        sleep(6);

        // Affiche le premier caractère des pages 1 et 2
        printf("Père - Premier caractère page 1: %c\n", map_parent[PAGE_SIZE]);
        printf("Père - Premier caractère page 2: %c\n", map_parent[2 * PAGE_SIZE]);

        // Remplit la page 2 de caractères 'c'
        memset(map_parent + 2 * PAGE_SIZE, 'c', PAGE_SIZE);

        // Attente de la fin du processus fils
        waitpid(pid, NULL, 0);

        // Découplage du segment
        munmap(map_parent, FILE_SIZE);
        close(fd);

        printf("Processus terminé.\n");
        exit(EXIT_SUCCESS);
    }
}