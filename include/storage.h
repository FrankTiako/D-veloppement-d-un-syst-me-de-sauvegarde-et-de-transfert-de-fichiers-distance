/*
 * storage.h — MEMBRE 5 (Stockage, sauvegarde et récupération)
 * ---------------------------------------------------------------
 * Organisation du dossier de stockage serveur.
 *
 * Implémenté dans : src/storage/storage.c
 * À inclure dans  : src/storage/storage.c, src/transfer/transfer.c,
 *                   src/server/client_handler.c
 *
 * Règles de sécurité :
 *   - Le client ne fournit JAMAIS un chemin : seulement un nom logique.
 *   - Rejeter "../", "/", "\", octets nuls, nom vide ou > 255 octets.
 *   - Doublon : refuser (RB_ERR_EXISTS), ne jamais écraser en silence.
 *   - Écriture atomique : fichier temporaire -> vérification -> rename().
 *
 * À FAIRE (Membre 5) :
 *   - Implémenter toutes les fonctions ci-dessous.
 *   - Tests uniquement dans tests/tmp/storage_member5/ (à supprimer après).
 *   - Fournir ces fonctions au Membre 4 (transfert).
 */
#ifndef STORAGE_H
#define STORAGE_H

#include <stddef.h>
#include <stdint.h>
#include "errors.h"

typedef struct {
    char     name[256];
    uint64_t size;
} storage_entry;

/* Initialise le dossier racine (le crée si besoin). */
int storage_init(const char *root_dir);

/* Vérifie un nom logique (RB_OK ou RB_ERR_BAD_NAME). */
int storage_validate_name(const char *logical_name);
int storage_exists(const char *logical_name);

/* Écriture (upload) : begin -> write* -> commit, ou abort en cas d'erreur. */
int  storage_begin(const char *logical_name, void **handle);
int  storage_write(void *handle, const void *data, size_t len);
int  storage_commit(void *handle);
void storage_abort(void *handle);

/* Lecture (download). */
int  storage_open_read(const char *logical_name, void **handle, uint64_t *size);
int  storage_read(void *handle, void *buf, size_t cap, size_t *nread);
void storage_close(void *handle);

/* Liste des fichiers ; libérer avec storage_list_free. */
int  storage_list(storage_entry **entries, size_t *count);
void storage_list_free(storage_entry *entries);

#endif /* STORAGE_H */
