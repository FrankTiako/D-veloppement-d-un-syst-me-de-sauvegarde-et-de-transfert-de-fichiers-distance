# Tester son module sans gêner les autres

## Principe
Chaque membre doit utiliser :
- sa propre branche Git ;
- ses propres fichiers de test ;
- son propre dossier temporaire ;
- un port de test convenu, différent du port de démonstration ;
- des données synthétiques, jamais les fichiers personnels ou les sauvegardes d'un autre membre.

## Convention de test
- Port de démonstration : à définir par l'équipe (ex. 5000).
- Ports de test : chaque test choisit un port libre ou un port attribué ; ne supposez pas qu'un port est toujours disponible.
- Stockage de test : `tests/tmp/<module>/`.
- Fixtures communes en lecture seule : `tests/fixtures/`.
- Nettoyage : supprimer uniquement le dossier temporaire créé par le test.

## Tests par module
| Module | Tests autonomes |
|---|---|
| Serveur | Démarrage, arrêt, 2/5 clients, déconnexion d'un client |
| Client | Connexion réussie/échouée, commande inconnue, fermeture |
| Transfert | Fichier vide, binaire, gros fichier, coupure réseau, empreinte |
| Stockage | Création, lecture, doublon, fichier absent, chemin interdit |
| Protocole | Encodage/décodage, longueur invalide, commande inconnue |
| Erreurs/qualité | Ressources libérées, aucune terminaison inattendue, erreurs simulées |

## Vérification de l'intégrité
Pour chaque test de transfert :
1. Créer un fichier synthétique.
2. Calculer son empreinte SHA-256.
3. Transférer le fichier.
4. Calculer l'empreinte du fichier reçu.
5. Comparer les empreintes et les tailles.

## Tests d'intégration
Les tests d'intégration sont exécutés par le responsable d'intégration sur une branche ou un environnement dédié, avec un répertoire de stockage distinct. Ils ne doivent pas être lancés sur le serveur de démonstration utilisé par les autres membres.

## Avant de lancer un test
- Vérifier que le port est libre.
- Vérifier que le dossier de test est bien celui du module.
- Ne pas lancer de suppression récursive sur un chemin configurable sans validation.
- Ne pas tester des commandes destructrices sur des données partagées.
