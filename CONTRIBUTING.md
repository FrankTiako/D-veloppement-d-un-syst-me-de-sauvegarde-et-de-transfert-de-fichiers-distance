# Contribuer au projet

## 1. Règles de base
- `main` contient uniquement des versions stables.
- `develop` est la branche d'intégration.
- Chaque tâche est développée dans une branche dédiée : `feature/<module>-<tache>`.
- Ne poussez jamais directement sur `main` ou `develop`.
- Une tâche = une Issue GitHub = une branche = une Pull Request.
- Ne commitez jamais de fichiers compilés, exécutables, fichiers utilisateurs, secrets ou sauvegardes réelles.

## 2. Avant de commencer
1. Lisez `docs/INSTRUCTIONS_MEMBRES.md` et le contrat de votre module.
2. Récupérez la dernière version de `develop`.
3. Créez votre branche depuis `develop`.
4. Vérifiez que vous pouvez compiler le squelette commun.
5. Développez uniquement dans les fichiers attribués à votre module.

Commandes :
```bash
git switch develop
git pull origin develop
git switch -c feature/nom-module-nom-tache
```

## 3. Pendant le développement
- N'éditez pas les fichiers d'un autre membre sans coordination.
- Si une interface commune doit changer, ouvrez d'abord une Issue ou une Pull Request de proposition.
- N'ajoutez pas de dépendance sans en discuter.
- Gérez les retours partiels de `send()` et `recv()` : un appel ne garantit pas le transfert de toutes les données demandées.
- Vérifiez les retours de `fopen`, `fread`, `fwrite`, `fclose`, `malloc`, `pthread_create`, etc.
- Utilisez des noms de fichiers sûrs côté serveur : ne faites jamais confiance à un chemin arbitraire envoyé par le client.

## 4. Avant la Pull Request
- Compilez sans avertissements évitables.
- Lancez vos tests isolés.
- Lancez les tests communs si votre module les concerne.
- Décrivez les fichiers modifiés, les tests exécutés et les limites connues.
- Demandez une revue à au moins un autre membre.

## 5. Intégration
Le responsable d'intégration fusionne dans `develop` après revue et tests. `main` ne reçoit que les versions validées.
