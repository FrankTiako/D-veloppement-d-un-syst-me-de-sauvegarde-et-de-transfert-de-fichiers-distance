/*
 * errors.h — MEMBRE 7 (Gestion des erreurs, sécurité et qualité)
 * ---------------------------------------------------------------
 * Codes d'erreur COMMUNS à tout le projet. Convention :
 *   - 0 (RB_OK) = succès ; toute autre valeur = erreur.
 *   - Les fonctions des autres modules retournent un int issu de rb_status.
 *
 * Implémenté dans : src/common/errors.c
 * À inclure dans  : src/common/errors.c (+ tous les modules qui retournent un statut)
 *
 * À FAIRE (Membre 7) :
 *   - Valider la liste des codes avec les membres 2, 3, 4, 5 et 6.
 *   - Implémenter rb_strerror() (un message lisible par code).
 *   - Préparer tests/integration/ (client absent, serveur arrêté, mauvais port,
 *     fichier inexistant, transfert interrompu).
 */
#ifndef ERRORS_H
#define ERRORS_H

typedef enum {
    RB_OK = 0,
    RB_ERR_ARG,         /* argument invalide                           */
    RB_ERR_NET,         /* erreur réseau (socket, connect, bind...)    */
    RB_ERR_CLOSED,      /* connexion fermée par l'autre côté           */
    RB_ERR_IO,          /* erreur fichier (open, read, write...)       */
    RB_ERR_PROTO,       /* message mal formé / commande inconnue       */
    RB_ERR_NOT_FOUND,   /* fichier absent                              */
    RB_ERR_EXISTS,      /* nom déjà utilisé (doublon refusé)           */
    RB_ERR_BAD_NAME,    /* nom logique invalide (ex. "../")            */
    RB_ERR_TOO_LARGE,   /* fichier ou nom trop grand                   */
    RB_ERR_INCOMPLETE,  /* transfert interrompu                        */
    RB_ERR_INTEGRITY,   /* taille ou empreinte SHA-256 différente      */
    RB_ERR_NOMEM,       /* malloc a échoué                             */
    RB_ERR_INTERNAL     /* erreur interne inattendue                   */
} rb_status;

/* Message lisible pour un code d'erreur (ne retourne jamais NULL). */
const char *rb_strerror(int code);

#endif /* ERRORS_H */
