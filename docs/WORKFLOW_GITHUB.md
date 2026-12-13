# Workflow GitHub de l'équipe

## Branches
- `main` : versions stables.
- `develop` : intégration continue.
- `feature/<module>-<tache>` : travail individuel.
- `fix/<module>-<bug>` : correction ciblée.

## Cycle d'une tâche
1. Le responsable crée une Issue avec objectif et critères d'acceptation.
2. Le membre s'assigne l'Issue.
3. Il crée sa branche depuis `develop`.
4. Il code et teste localement.
5. Il pousse sa branche.
6. Il ouvre une Pull Request vers `develop`.
7. Un autre membre relit le code.
8. Le responsable d'intégration vérifie les tests et fusionne.

## Modèle d'Issue
**Objectif :**
**Périmètre de fichiers :**
**Dépendances :**
**Critères d'acceptation :**
**Tests à fournir :**
**Hors périmètre :**

## Modèle de Pull Request
**Résumé :**
**Issue liée :**
**Fichiers modifiés :**
**Tests exécutés et résultats :**
**Risques / limites :**
**Contrat public modifié ?** Oui / Non

## Règle de fusion
Pas de fusion si :
- le projet ne compile plus ;
- les tests du module échouent ;
- le contrat commun n'est pas respecté ;
- des fichiers compilés, secrets ou données de test personnelles sont ajoutés.

Résumé : ajout des headers d'interface de chaque membre dans include/
Fichiers modifiés : include/client.h, config.h, errors.h, protocol.h, server.h, storage.h, transfer.h
Tests exécutés : compilation des 7 headers ensemble (gcc -std=c11 -Wall -Wextra -Wpedantic), sans avertissement
Risques / limites : signatures et codes d'erreur à valider par l'équipe ; config.h est une proposition (port 5000)
Contrat public modifié ? Oui, première version des interfaces
