# Contrats entre modules — à valider avant le développement

Ce document évite que chaque membre invente ses propres fonctions ou formats. Les signatures ci-dessous sont des propositions : le groupe doit les valider une fois, puis éviter les changements incompatibles.

## 1. Règles de conception
- Les en-têtes partagés se trouvent dans `include/`.
- Chaque fonction retourne un statut explicite ou une valeur documentée.
- Les tailles utilisent `size_t` côté mémoire et un entier de taille fixe sur le réseau.
- Les chemins locaux ne sont jamais fournis librement par le client.
- Le protocole doit être indépendant des frontières des appels `send()` et `recv()`.

## 2. Contrat de protocole proposé
Chaque requête commence par un en-tête fixe contenant au minimum :
- une signature/version du protocole ;
- un code de commande ;
- la longueur du nom logique ;
- la taille du contenu (pour UPLOAD) ;
- un identifiant de requête ou un statut selon le sens.

Tous les entiers multi-octets transmis sur le réseau doivent utiliser un ordre d'octets défini (ordre réseau / big-endian). Ne transmettez pas directement une `struct` C brute : son padding et son endianess peuvent varier.

Commandes MVP :
- `UPLOAD` : métadonnées puis exactement N octets de fichier.
- `DOWNLOAD` : nom logique, puis réponse et N octets.
- `LIST` : réponse contenant un nombre d'éléments et leurs noms/tailles.
- `QUIT` : fermeture propre.
- Réponse : statut explicite (`OK`, `ERROR`) et code d'erreur.

Limites initiales suggérées (à confirmer) :
- nom logique : 255 octets maximum ;
- taille maximale de fichier : configurable ;
- bloc de transfert : 64 KiB ;
- nombre maximal de clients : configurable.

## 3. Interfaces C proposées
Les membres concernés doivent compléter les signatures et commentaires avant codage.

### Réseau
```c
/* Envoie exactement len octets, sauf erreur. */
int send_all(int fd, const void *buffer, size_t len);

/* Reçoit exactement len octets, sauf fermeture/erreur. */
int recv_all(int fd, void *buffer, size_t len);
```

### Stockage
```c
/* Stocke sous un nom logique validé dans le répertoire serveur. */
int storage_begin(const char *logical_name, void **handle);
int storage_write(void *handle, const void *data, size_t len);
int storage_commit(void *handle);
void storage_abort(void *handle);
```

### Transfert
```c
int transfer_receive_upload(int socket_fd, const char *logical_name,
                             uint64_t file_size);
int transfer_send_download(int socket_fd, const char *logical_name);
```

Ces signatures sont indicatives : elles doivent être adaptées au contrat final du groupe.

## 4. Gestion des collisions
Décidez avant implémentation ce qui se passe si deux clients envoient le même nom :
- refuser le second ;
- créer une version distincte ;
- remplacer uniquement après autorisation explicite.

Pour le MVP, le choix le plus sûr est de refuser le doublon ou de générer un identifiant unique. Ne remplacez jamais silencieusement un fichier existant.

## 5. Écriture atomique
Un upload ne doit pas apparaître comme valide avant la fin du transfert. Écrivez d'abord dans un fichier temporaire, vérifiez la taille et l'intégrité, puis renommez-le vers son nom final. En cas d'erreur, supprimez le fichier temporaire.
