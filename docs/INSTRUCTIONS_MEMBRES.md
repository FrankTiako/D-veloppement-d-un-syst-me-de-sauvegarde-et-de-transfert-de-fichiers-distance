# Consignes de travail — équipe de 7 membres

## Règles communes à tous
1. Chaque membre travaille sur sa propre branche Git.
2. Chaque membre possède un périmètre de fichiers clairement défini.
3. Ne modifiez jamais les interfaces partagées sans validation.
4. Écrivez des fonctions courtes, documentées et vérifiant les erreurs.
5. Fournissez au moins un test reproductible pour chaque fonctionnalité.
6. Utilisez uniquement des fichiers de test dans `tests/fixtures/` ou un dossier temporaire.
7. Ne testez jamais en écrivant dans le dossier de stockage d'un autre membre.
8. Avant toute Pull Request, synchronisez votre branche avec `develop`, compilez et exécutez vos tests.

---

## Membre 1 — Responsable intégration et architecture
**Mission**
- Maintenir la structure du dépôt, le Makefile et les conventions.
- Définir les interfaces communes avec les autres membres.
- Intégrer les Pull Requests dans `develop`.
- Vérifier que l'application complète démarre et s'arrête proprement.

**Fichiers principaux**
- `README.md`
- `Makefile`
- `docs/`
- `src/server/main.c` (point d'entrée serveur)
- `src/client/main.c` (point d'entrée client), en coordination avec le membre 3.

**À ne pas faire**
- Ne réécrivez pas les modules des autres membres.
- Ne fusionnez pas un module qui ne respecte pas son contrat ou qui ne passe pas ses tests.

**Tests isolés**
- Vérifier la structure et les commandes de compilation.
- Démarrer le serveur avec une configuration de test.
- Vérifier son arrêt propre avec Ctrl+C.
- Tester l'intégration sur un port de test et un dossier de stockage temporaire.

---

## Membre 2 — Serveur TCP et connexions simultanées
**Mission**
- Créer le socket serveur, le lier à une adresse/port et écouter.
- Accepter plusieurs clients.
- Créer un thread par client (première version) et gérer sa fin.
- Fermer correctement les sockets et libérer les ressources.

**Fichiers principaux**
- `src/server/server.c`
- `src/server/client_handler.c`
- `include/server.h`

**Tests isolés**
- Lancer le serveur sur un port de test réservé à l'équipe.
- Se connecter avec 2, puis 5 clients de test.
- Déconnecter un client et vérifier que les autres continuent.
- Arrêter le serveur et vérifier qu'aucun thread/socket ne reste bloqué.

**Critère d'acceptation**
Plusieurs clients peuvent rester connectés simultanément sans bloquer l'acceptation de nouveaux clients.

---

## Membre 3 — Client TCP
**Mission**
- Créer le programme client.
- Se connecter à une adresse et un port fournis en paramètres.
- Envoyer les commandes définies dans le protocole.
- Lire les réponses du serveur et afficher les erreurs compréhensibles.
- Se déconnecter proprement.

**Fichiers principaux**
- `src/client/client.c`
- `src/client/cli.c`
- `include/client.h`

**Tests isolés**
- Se connecter au serveur de test.
- Tester serveur indisponible, port incorrect et déconnexion.
- Envoyer une commande inconnue et vérifier le message d'erreur.
- Ne pas utiliser de vrais fichiers personnels.

**Critère d'acceptation**
Le client se connecte, envoie une commande, reçoit une réponse et gère proprement les erreurs de connexion.

---

## Membre 4 — Transfert de fichiers
**Mission**
- Implémenter l'envoi et la réception des octets.
- Gérer les fichiers binaires et les transferts par blocs.
- Implémenter des fonctions robustes de lecture/écriture réseau (`send_all`/`recv_all` ou équivalent).
- Détecter les transferts incomplets.

**Fichiers principaux**
- `src/transfer/transfer.c`
- `include/transfer.h`
- Tests associés dans `tests/transfer/`

**Tests isolés**
- Tester un fichier vide, un petit fichier texte, une image et un fichier de plusieurs mégaoctets.
- Comparer les tailles et empreintes SHA-256 avant/après.
- Simuler une coupure de connexion en cours de transfert.
- Utiliser un serveur/client de test ou des sockets locales dédiées.

**Critère d'acceptation**
Le fichier reçu est identique à l'original ; un transfert interrompu est signalé comme incomplet et n'est pas présenté comme une sauvegarde valide.

---

## Membre 5 — Stockage, sauvegarde et récupération
**Mission**
- Définir l'organisation du dossier de stockage serveur.
- Créer, ouvrir, lire et écrire les fichiers sauvegardés.
- Lister les fichiers disponibles.
- Définir le comportement en cas de nom déjà utilisé.
- Éviter les chemins arbitraires et les traversées de répertoires (`../`).

**Fichiers principaux**
- `src/storage/storage.c`
- `include/storage.h`
- Tests associés dans `tests/storage/`

**Tests isolés**
- Utiliser exclusivement `tests/tmp/storage_member5/`.
- Tester création, lecture, liste, fichier absent, nom dupliqué et permissions refusées.
- Vérifier qu'un chemin contenant `../` est rejeté.
- Supprimer le dossier temporaire après les tests.

**Critère d'acceptation**
Les fichiers sont stockés dans le répertoire autorisé et ne peuvent pas écraser ou lire des fichiers arbitraires du système.

---

## Membre 6 — Protocole applicatif et métadonnées
**Mission**
- Définir le format des messages échangés.
- Encoder/décoder les commandes, statuts, noms et tailles.
- Documenter l'ordre des champs et leur représentation réseau.
- Si l'équipe retient SQLite, gérer les métadonnées (nom logique, taille, propriétaire, date, empreinte).

**Fichiers principaux**
- `src/protocol/protocol.c`
- `include/protocol.h`
- `src/database/metadata.c` (uniquement si SQLite est validé)

**Tests isolés**
- Tester l'encodage/décodage de chaque commande.
- Tester champs manquants, longueurs invalides et commandes inconnues.
- Tester les valeurs limites et les tailles excessives.
- Les tests de protocole doivent fonctionner sans démarrer le serveur complet.

**Critère d'acceptation**
Client et serveur interprètent exactement le même format de message, sans dépendre de la taille des paquets TCP.

---

## Membre 7 — Gestion des erreurs, sécurité et qualité
**Mission**
- Définir une convention commune de codes d'erreur.
- Vérifier les erreurs réseau, système et fichiers.
- Préparer les tests d'intégration et de charge légère.
- Vérifier les fuites de ressources et les cas de déconnexion.
- Coordonner les contrôles de sécurité avec les membres 2, 3, 4 et 5.

**Fichiers principaux**
- `src/common/errors.c`
- `include/errors.h`
- `tests/integration/`
- `docs/TESTS_ISOLES.md`

**Tests isolés**
- Tester client absent, serveur arrêté, mauvais port, fichier inexistant, disque non accessible et transfert interrompu.
- Vérifier les messages d'erreur et l'absence de crash.
- Sur Linux, proposer AddressSanitizer/UndefinedBehaviorSanitizer et Valgrind si disponibles.

**Critère d'acceptation**
Les erreurs prévues sont signalées, les ressources sont libérées et le serveur continue à fonctionner après une erreur client ordinaire.

---

## Dépendances entre membres
- Membre 6 définit le protocole avec les membres 2, 3 et 4 avant leur implémentation.
- Membre 1 valide les interfaces et organise l'intégration.
- Membre 4 dépend des contrats réseau et stockage.
- Membre 5 fournit les fonctions de stockage au membre 4.
- Membre 7 teste progressivement chaque module.
- Tous les membres écrivent et exécutent leurs propres tests.
