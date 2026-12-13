/*
 * config.h — MEMBRE 1 (Responsable intégration et architecture)
 * ---------------------------------------------------------------
 * Valeurs par défaut communes. Proposition à valider par l'équipe :
 * modifier une valeur ici impacte tout le monde (voir CONTRIBUTING.md).
 *
 * À inclure dans : src/server/main.c, src/client/main.c
 *
 * À FAIRE (Membre 1) :
 *   - Valider avec l'équipe le port de démonstration et les limites.
 *   - Faire respecter ces constantes dans server/main.c et client/main.c.
 *   - Compléter le Makefile (cibles server, client, test, clean).
 */
#ifndef CONFIG_H
#define CONFIG_H

#define DEFAULT_PORT         5000      /* port de démonstration (à confirmer) */
#define DEFAULT_STORAGE_DIR  "storage" /* dossier de stockage du serveur      */
#define DEFAULT_MAX_CLIENTS  32        /* clients simultanés maximum          */

#endif /* CONFIG_H */
