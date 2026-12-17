#include "errors.h"

/* Un message par code, dans l'ordre exact de l'enum rb_status. */
static const char *const messages[] = {
    "Succes",                                   /* RB_OK             */
    "Argument invalide",                        /* RB_ERR_ARG        */
    "Erreur reseau",                            /* RB_ERR_NET        */
    "Connexion fermee par l'autre cote",        /* RB_ERR_CLOSED     */
    "Erreur de lecture/ecriture de fichier",    /* RB_ERR_IO         */
    "Message du protocole invalide",            /* RB_ERR_PROTO      */
    "Fichier introuvable",                      /* RB_ERR_NOT_FOUND  */
    "Un fichier portant ce nom existe deja",    /* RB_ERR_EXISTS     */
    "Nom de fichier invalide",                  /* RB_ERR_BAD_NAME   */
    "Fichier ou nom trop grand",                /* RB_ERR_TOO_LARGE  */
    "Transfert interrompu",                     /* RB_ERR_INCOMPLETE */
    "Controle d'integrite echoue",              /* RB_ERR_INTEGRITY  */
    "Memoire insuffisante",                     /* RB_ERR_NOMEM      */
    "Erreur interne"                            /* RB_ERR_INTERNAL   */
};

#define NB_MESSAGES (sizeof(messages) / sizeof(messages[0]))

const char *rb_strerror(int code)
{
    if (code < 0 || (unsigned)code >= NB_MESSAGES)
        return "Code d'erreur inconnu";
    return messages[code];
}