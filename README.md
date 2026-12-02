# Remote Backup C

Application client/serveur TCP en langage C permettant à plusieurs clients de sauvegarder et de récupérer des fichiers sur un serveur distant.

## Objectifs de la première version (MVP)
- Connexions TCP simultanées.
- Commandes `UPLOAD`, `DOWNLOAD`, `LIST` et `QUIT`.
- Transfert de fichiers binaires par blocs.
- Gestion des erreurs réseau et des entrées/sorties.
- Vérification d'intégrité des fichiers transférés.

## Organisation
- `src/` : code source partagé, organisé par module.
- `include/` : interfaces (`.h`) communes.
- `tests/` : tests unitaires et d'intégration.
- `docs/` : consignes, contrats entre modules et procédures.
- `build/` : fichiers compilés (non versionnés).
- `storage/` : stockage local du serveur (non versionné).

## Démarrage
Lisez impérativement ces documents avant de coder :
1. [`docs/INSTRUCTIONS_MEMBRES.md`](docs/INSTRUCTIONS_MEMBRES.md)
2. [`docs/CONTRATS_MODULES.md`](docs/CONTRATS_MODULES.md)
3. [`docs/TESTS_ISOLES.md`](docs/TESTS_ISOLES.md)
4. [`CONTRIBUTING.md`](CONTRIBUTING.md)

## Environnement de référence
Le projet doit être développé et testé dans un environnement commun choisi par l'équipe avant la phase d'implémentation. Pour une première version POSIX, Linux ou WSL2 avec GCC et pthread est recommandé.
Ne mélangez pas du code Winsock et du code POSIX dans un même module. Si Windows natif est retenu, une couche de compatibilité réseau devra être définie collectivement.

## Règle essentielle
Ne modifiez pas les fichiers d'interface partagés (`include/`) sans accord de l'équipe. Chaque module doit respecter les contrats documentés et passer ses tests isolés avant une Pull Request.
