#include <stdio.h>
#include <string.h>
#include "errors.h"

static int echecs = 0;

#define VERIFIER(cond, nom) do { \
    if (cond) printf("[OK]    %s\n", nom); \
    else { printf("[ECHEC] %s\n", nom); echecs++; } \
} while (0)

int main(void)
{
    /* Chaque code connu doit avoir un message non vide. */
    int tous_ok = 1;
    for (int c = RB_OK; c <= RB_ERR_INTERNAL; c++) {
        const char *m = rb_strerror(c);
        if (m == NULL || m[0] == '\0') tous_ok = 0;
    }
    VERIFIER(tous_ok, "chaque code a un message non vide");

    VERIFIER(strcmp(rb_strerror(RB_OK), "Succes") == 0, "RB_OK -> Succes");
    VERIFIER(strcmp(rb_strerror(RB_ERR_NOT_FOUND), "Fichier introuvable") == 0,
             "RB_ERR_NOT_FOUND -> Fichier introuvable");
    VERIFIER(strcmp(rb_strerror(RB_ERR_INTERNAL), "Erreur interne") == 0,
             "dernier code de l'enum correct (ordre enum/tableau)");

    /* Codes hors limites : jamais NULL, jamais de plantage. */
    VERIFIER(rb_strerror(-1) != NULL, "code negatif -> message, pas NULL");
    VERIFIER(rb_strerror(9999) != NULL, "code trop grand -> message, pas NULL");

    printf("%s\n", echecs == 0 ? "Tous les tests passent." : "Des tests ont echoue.");
    return echecs != 0;
}