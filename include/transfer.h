/*
 * transfer.h — MEMBRE 4 (Transfert de fichiers)
 * ---------------------------------------------------------------
 * Envoi/réception des octets par blocs, fichiers binaires.
 *
 * Implémenté dans : src/transfer/transfer.c
 * À inclure dans  : src/transfer/transfer.c, src/server/client_handler.c,
 *                   src/client/client.c
 * Dépend de       : protocol.h (PROTO_BLOCK_SIZE), storage.h (Membre 5),
 *                   errors.h
 *
 * Rappel : send()/recv() peuvent traiter MOINS d'octets que demandé.
 * D'où send_all / recv_all (boucle jusqu'au total ou à l'erreur).
 *
 * À FAIRE (Membre 4) :
 *   - Implémenter send_all / recv_all (gérer EINTR et les envois partiels).
 *   - Upload : écrire via storage_begin/write/commit ; en cas d'échec,
 *     storage_abort -> un transfert interrompu n'est JAMAIS une sauvegarde valide.
 *   - Vérifier la taille reçue (et l'empreinte SHA-256 pour les tests).
 *   - Tests : fichier vide, texte, image, plusieurs Mo, coupure réseau.
 */
#ifndef TRANSFER_H
#define TRANSFER_H

#include <stddef.h>
#include <stdint.h>
#include "errors.h"

/* Envoie exactement len octets, sauf erreur. Retour : rb_status. */
int send_all(int fd, const void *buffer, size_t len);

/* Reçoit exactement len octets, sauf fermeture/erreur
 * (fermeture avant len octets -> RB_ERR_CLOSED ou RB_ERR_INCOMPLETE). */
int recv_all(int fd, void *buffer, size_t len);

/* Serveur : reçoit file_size octets et les stocke sous logical_name. */
int transfer_receive_upload(int socket_fd, const char *logical_name,
                            uint64_t file_size);

/* Serveur : envoie le contenu du fichier logical_name par blocs. */
int transfer_send_download(int socket_fd, const char *logical_name);

#endif /* TRANSFER_H */
