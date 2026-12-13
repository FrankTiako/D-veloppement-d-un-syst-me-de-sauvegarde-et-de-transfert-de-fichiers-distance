/*
 * client.h — MEMBRE 3 (Client TCP)
 * ---------------------------------------------------------------
 * Programme client : connexion, commandes, affichage des erreurs.
 *
 * Implémenté dans : src/client/client.c (réseau), src/client/cli.c (interface)
 * À inclure dans  : client.c, cli.c, src/client/main.c (Membre 1)
 * Dépend de       : protocol.h, transfer.h, errors.h
 *
 * À FAIRE (Membre 3) :
 *   - Adresse et port en paramètres (ex. ./client 127.0.0.1 5000).
 *   - Commandes : upload, download, list, quit.
 *   - Messages d'erreur compréhensibles via rb_strerror().
 *   - Tests : serveur indisponible, port incorrect, commande inconnue.
 *   - Ne jamais utiliser de vrais fichiers personnels (tests/fixtures/).
 */
#ifndef CLIENT_H
#define CLIENT_H

#include <stdint.h>
#include "errors.h"

/* Réseau */
int  client_connect(const char *host, uint16_t port, int *fd);
int  client_upload(int fd, const char *local_path, const char *logical_name);
int  client_download(int fd, const char *logical_name, const char *dest_path);
int  client_list(int fd);
int  client_quit(int fd);
void client_close(int fd);

/* Interface en ligne de commande (boucle de saisie). */
int  cli_run(int argc, char **argv);

#endif /* CLIENT_H */
