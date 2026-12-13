/*
 * server.h — MEMBRE 2 (Serveur TCP et connexions simultanées)
 * ---------------------------------------------------------------
 * Socket serveur, acceptation de plusieurs clients, un thread par client.
 *
 * Implémenté dans : src/server/server.c, src/server/client_handler.c
 * À inclure dans  : server.c, client_handler.c, src/server/main.c (Membre 1)
 * Dépend de       : protocol.h, transfer.h, storage.h, errors.h
 * Compilation     : -pthread (déjà dans LDLIBS du Makefile)
 *
 * À FAIRE (Membre 2) :
 *   - socket / bind / listen / accept ; SO_REUSEADDR.
 *   - pthread_create par client (détaché) ; libérer client_ctx à la fin.
 *   - client_handler : lire l'en-tête, aiguiller UPLOAD / DOWNLOAD / LIST / QUIT.
 *   - Un client qui plante ne doit pas arrêter le serveur.
 *   - Arrêt propre (Ctrl+C) sans socket ni thread bloqué.
 *   - Tests : 2 puis 5 clients, déconnexion d'un client, arrêt du serveur.
 */
#ifndef SERVER_H
#define SERVER_H

#include <netinet/in.h>
#include <stdint.h>
#include "errors.h"

typedef struct {
    uint16_t    port;
    int         max_clients;
    const char *storage_dir;
} server_config;

/* Contexte transmis au thread d'un client (alloué par accept, libéré par le thread). */
typedef struct {
    int                fd;
    struct sockaddr_in addr;
} client_ctx;

/* Crée, lie et met en écoute le socket serveur. */
int  server_start(const server_config *cfg, int *listen_fd);

/* Boucle d'acceptation (bloque jusqu'à server_stop). */
int  server_run(int listen_fd);

/* Demande l'arrêt (utilisable depuis un gestionnaire de signal : simple drapeau). */
void server_stop(void);

/* Point d'entrée du thread d'un client : arg = client_ctx *. */
void *client_handler(void *arg);

#endif /* SERVER_H */
