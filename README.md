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


## Démarrage rapide (première fois)

### 1. Cloner le dépôt (une seule fois)
```bash
git clone https://github.com/FrankTiako/D-veloppement-d-un-syst-me-de-sauvegarde-et-de-transfert-de-fichiers-distance.git
cd D-veloppement-d-un-syst-me-de-sauvegarde-et-de-transfert-de-fichiers-distance
```

### 2. Se présenter à Git (une seule fois)
```bash
git config --global user.name "Ton Nom"
git config --global user.email "ton.email@exemple.com"
```

### 3. Créer sa branche (à chaque nouvelle tâche)
```bash
git switch develop
git pull origin develop
git switch -c feature/<module>-<tache>
```

| Membre | Module | Exemple de branche | Header à lire |
|---|---|---|---|
| 1 | Intégration | `feature/integration-makefile-main` | `include/config.h` |
| 2 | Serveur | `feature/server-accept-clients` | `include/server.h` |
| 3 | Client | `feature/client-cli-connect` | `include/client.h` |
| 4 | Transfert | `feature/transfer-send-recv` | `include/transfer.h` |
| 5 | Stockage | `feature/storage-save-read` | `include/storage.h` |
| 6 | Protocole | `feature/protocol-encode-decode` | `include/protocol.h` |
| 7 | Erreurs / qualité | `feature/errors-strerror-tests` | `include/errors.h` |

### 4. Travailler et sauvegarder
```bash
git status                       # voir ce qui a changé
git add src/<ton_module>/        # ajouter UNIQUEMENT tes fichiers
git commit -m "feat(<module>): description courte"
```

### 5. Envoyer sa branche sur GitHub
```bash
git push -u origin feature/<module>-<tache>
```
(les fois suivantes, `git push` suffit)

### 6. Ouvrir une Pull Request
1. Sur GitHub, clique sur « Compare & pull request ».
2. Base : `develop`. Jamais `main`.
3. Remplis le modèle de `docs/WORKFLOW_GITHUB.md`.
4. Demande une relecture à un autre membre.

### Règles à ne pas oublier
- Ne jamais pousser directement sur `main` ou `develop`.
- Ne modifier que les fichiers de ton module (voir `docs/INSTRUCTIONS_MEMBRES.md`).
- Ne jamais modifier un fichier de `include/` sans l'accord de l'équipe.
- Avant la PR : `git pull origin develop`, compiler, lancer ses tests.
