#include <stdio.h>
#include <stdlib.h>
#include "readcmd.h"
#include <stdbool.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <signal.h>
#include <fcntl.h>
#include <dirent.h>

// Handler pour les signaux SIGCHLD (gestion des processus enfants)
void traitement(int sig) {
    int status;
    pid_t pid_termine = waitpid(-1, &status, WNOHANG|WUNTRACED|WCONTINUED);

    if (pid_termine <= 0) {
        return;
    }

    // Gestion de différents états des processus enfants
    if (WIFEXITED(status)) {
        // Processus terminé normalement
    }
    else if (WIFSTOPPED(status)) {
        // Processus suspendu (Ctrl+Z)
    }
    else if (WIFCONTINUED(status)) {
        // Processus repris (commande 'fg' ou 'bg')
    }
}

// Handler pour SIGINT (Ctrl+C)
void Stop(int sig) {
    write(STDOUT_FILENO, "\n", 2);
}

int main(void) {
    bool fini = false;

    // Configuration du signal SIGINT (Ctrl+C)
    struct sigaction sigint_action;
    sigint_action.sa_handler = Stop;
    sigint_action.sa_flags = SA_RESTART;
    sigemptyset(&sigint_action.sa_mask);
    if (sigaction(SIGINT, &sigint_action, NULL) == -1) {
        perror("sigaction pour SIGINT");
        exit(EXIT_FAILURE);
    }

    // Configuration du signal SIGCHLD (pour surveiller les enfants)
    struct sigaction action;
    action.sa_handler = traitement;
    action.sa_flags = SA_RESTART;
    sigemptyset(&action.sa_mask);
    if (sigaction(SIGCHLD, &action, NULL) == -1) {
        perror("sigaction");
        exit(EXIT_FAILURE);
    }

    while (!fini) {
        printf(">");
        struct cmdline *commande = readcmd(); // Lecture de la commande utilisateur

        if (commande == NULL) {
            perror("erreur lecture commande");
            exit(EXIT_FAILURE);
        } else {
            if (commande->err) {
                printf("erreur saisie de la commande : %s\n", commande->err);
            } else {
                int indexseq = 0;
                char **cmd = commande->seq[indexseq];

                if (cmd[0]) {
                    // Commande "exit"
                    if (strcmp(cmd[0], "exit") == 0) {
                        fini = true;
                        printf("Au revoir ...\n");
                    }

                    // Commande "cd"
                    else if (strcmp(cmd[0], "cd") == 0) {
                        char *cd;
                        cd = (cmd[1] == NULL) ? getenv("HOME") : cmd[1];
                        if (chdir(cd) < 0) {
                            perror("cd erreur");
                        }
                    }

                    // Commande "dir"
                    else if (strcmp(cmd[0], "dir") == 0) {
                        char *chemin = (cmd[1] == NULL) ? "." : cmd[1];
                        DIR *dirpt = opendir(chemin);
                        if (dirpt == NULL) {
                            perror("opendir erreur");
                        } else {
                            struct dirent *dirinfo;
                            while ((dirinfo = readdir(dirpt)) != NULL) {
                                printf("%s\n", dirinfo->d_name);
                            }
                            closedir(dirpt);
                        }
                    }

                    // Commandes externes, éventuellement en pipeline
                    else {
                        int tailleSeq = 0;
                        while (commande->seq[tailleSeq] != NULL) {
                            tailleSeq++;
                        }

                        // Masquage des signaux Ctrl+C / Ctrl+Z pendant le fork
                        struct sigaction ctrlMasque;
                        ctrlMasque.sa_flags = SA_RESTART;
                        sigemptyset(&ctrlMasque.sa_mask);
                        sigaddset(&ctrlMasque.sa_mask, SIGINT);
                        sigaddset(&ctrlMasque.sa_mask, SIGTSTP);
                        sigprocmask(SIG_BLOCK, &ctrlMasque.sa_mask, NULL);

                        int tubes[tailleSeq-1][2]; // Création des pipes
                        for (int i = 0; i < tailleSeq-1; i++) {
                            if (pipe(tubes[i]) < 0) {
                                perror("pipe");
                                exit(EXIT_FAILURE);
                            }
                        }

                        pid_t pidfils[tailleSeq];
                        for (int i = 0; i < tailleSeq; i++) {
                            pidfils[i] = fork();

                            if (pidfils[i] == -1) {
                                perror("Erreur à la création du fils");
                                exit(EXIT_FAILURE);
                            }

                            else if (pidfils[i] == 0) {
                                // Dégroupement si processus en arrière-plan
                                if (commande->backgrounded != NULL) {
                                    if (setpgrp() < 0) {
                                        perror("degroupe");
                                        exit(EXIT_FAILURE);
                                    }
                                }

                                sigprocmask(SIG_UNBLOCK, &ctrlMasque.sa_mask, NULL);

                                // Redirection entrée
                                if (i > 0) {
                                    dup2(tubes[i-1][0], STDIN_FILENO);
                                } else if (commande->in != NULL) {
                                    int fd_in = open(commande->in, O_RDONLY);
                                    if (fd_in < 0) {
                                        perror("ouverture du in");
                                        exit(EXIT_FAILURE);
                                    }
                                    dup2(fd_in, STDIN_FILENO);
                                    close(fd_in);
                                }

                                // Redirection sortie
                                if (i < tailleSeq-1) {
                                    dup2(tubes[i][1], STDOUT_FILENO);
                                } else if (commande->out != NULL) {
                                    int fd_out = open(commande->out, O_WRONLY | O_CREAT | O_TRUNC, 0644);
                                    if (fd_out < 0) {
                                        perror("ouverture du out");
                                        exit(EXIT_FAILURE);
                                    }
                                    dup2(fd_out, STDOUT_FILENO);
                                    close(fd_out);
                                }

                                // Fermeture des descripteurs de pipes inutiles
                                for (int j = 0; j < tailleSeq-1; j++) {
                                    close(tubes[j][0]);
                                    close(tubes[j][1]);
                                }

                                // Exécution de la commande
                                execvp(commande->seq[i][0], commande->seq[i]);
                                perror("Echec exec");
                                exit(EXIT_FAILURE);
                            }
                        }

                        // Fermeture des pipes dans le père
                        for (int j = 0; j < tailleSeq-1; j++) {
                            close(tubes[j][0]);
                            close(tubes[j][1]);
                        }

                        // Attente des fils (sauf si background)
                        if (commande->backgrounded == NULL) {
                            for (int i = 0; i < tailleSeq; i++) {
                                waitpid(pidfils[i], NULL, 0);
                            }
                        }

                        sigprocmask(SIG_UNBLOCK, &ctrlMasque.sa_mask, NULL);

                        // Affichage (optionnel) des commandes exécutées
                        for (int i = 0; i < tailleSeq; i++) {
                            int indexcmd = 0;
                            while (commande->seq[i][indexcmd]) {
                                indexcmd++;
                            }
                        }
                    }
                }
                indexseq++;
            }
        }
    }

    return EXIT_SUCCESS;
}
