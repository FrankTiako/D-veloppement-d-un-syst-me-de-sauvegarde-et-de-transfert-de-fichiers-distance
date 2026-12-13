/*
 * protocol.h — MEMBRE 6 (Protocole applicatif et métadonnées)
 * ---------------------------------------------------------------
 * Format des messages échangés entre client et serveur.
 *
 * Implémenté dans : src/protocol/protocol.c
 * À inclure dans  : src/protocol/protocol.c, src/server/client_handler.c,
 *                   src/client/client.c, src/transfer/transfer.c
 *
 * En-tête réseau fixe (20 octets, big-endian / ordre réseau) :
 *   magic(4) | version(1) | command(1) | name_len(2) | content_size(8) | id_ou_statut(4)
 * Ne JAMAIS envoyer une struct C brute : encoder champ par champ (htons/htonl...).
 *
 * À FAIRE (Membre 6) :
 *   - Valider ce format avec les membres 2, 3 et 4 AVANT leur implémentation.
 *   - Implémenter encode/decode de l'en-tête et des entrées de LIST.
 *   - Rejeter : magic/version inconnus, commande inconnue, name_len > 255,
 *     taille excessive.
 *   - Tests sans serveur complet (tests/protocol/).
 */
#ifndef PROTOCOL_H
#define PROTOCOL_H

#include <stddef.h>
#include <stdint.h>
#include "errors.h"

#define PROTO_MAGIC         0x52424B50u  /* "RBKP" */
#define PROTO_VERSION       1
#define PROTO_HEADER_SIZE   20
#define PROTO_MAX_NAME_LEN  255
#define PROTO_BLOCK_SIZE    65536        /* 64 KiB */

typedef enum {
    CMD_UPLOAD = 1,
    CMD_DOWNLOAD,
    CMD_LIST,
    CMD_QUIT,
    CMD_RESPONSE     /* réponse du serveur : le champ id_ou_statut = rb_status */
} proto_command;

/* Représentation en mémoire (PAS celle du réseau). */
typedef struct {
    uint8_t  version;
    uint8_t  command;       /* proto_command                                  */
    uint16_t name_len;      /* longueur du nom logique qui suit l'en-tête     */
    uint64_t content_size;  /* octets de fichier à suivre (UPLOAD/DOWNLOAD)   */
    uint32_t id_or_status;  /* requête : identifiant ; réponse : rb_status    */
} proto_header;

/* Un élément de la réponse à LIST. */
typedef struct {
    char     name[PROTO_MAX_NAME_LEN + 1];
    uint64_t size;
} proto_list_entry;

/* En-tête <-> tampon de PROTO_HEADER_SIZE octets. Retour : rb_status. */
int proto_encode_header(const proto_header *h, uint8_t buf[PROTO_HEADER_SIZE]);
int proto_decode_header(const uint8_t buf[PROTO_HEADER_SIZE], proto_header *h);

/* Entrées de LIST. *written / *consumed = octets utilisés dans buf. */
int proto_encode_list_entry(const proto_list_entry *e, uint8_t *buf,
                            size_t cap, size_t *written);
int proto_decode_list_entry(const uint8_t *buf, size_t len,
                            proto_list_entry *e, size_t *consumed);

#endif /* PROTOCOL_H */
