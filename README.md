# SmartShop — Application de gestion commerciale

Application desktop développée dans le cadre du projet de fin d'études à l'ESPRIT. SmartShop centralise la gestion d'une boutique et de ses opérations quotidiennes dans une interface graphique Qt moderne, connectée à une base de données relationnelle.

## Présentation

Le projet fournit une solution de gestion destinée à simplifier le suivi des données commerciales et administratives : produits/boutiques, transactions, locataires, employés, réclamations et événements. L'application propose également des tableaux de recherche et de tri, des statistiques et l'export des données afin de faciliter le pilotage et la production de rapports.

## Fonctionnalités principales

- Authentification et interface principale avec navigation par modules.
- Gestion CRUD des boutiques, transactions, locataires et employés.
- Suivi des réclamations et des événements avec calendrier et historique.
- Recherche, filtrage, tri et validation des données dans les tableaux.
- Tableaux de bord et visualisations statistiques, notamment graphiques et analyses récapitulatives.
- Génération de rapports PDF et export Excel/CSV.
- Communication série avec une carte Arduino.
- Intégration de notifications SMS et de fonctionnalités de communication par e-mail/API.
- Gestion de documents et extraction de données à partir de fichiers lorsque le module concerné est utilisé.

## Technologies

- C++17
- Qt 6 (Widgets, SQL, Network, SerialPort, Charts, PrintSupport, Multimedia et Core5Compat)
- qmake
- Oracle Database XE via le pilote ODBC `QODBC`
- Arduino via communication série
- MinGW/LLVM-MinGW sous Windows

## Organisation du code

| Élément | Rôle |
| --- | --- |
| `mainwindow.*` | Fenêtre principale, navigation et orchestration des modules |
| `login.*` | Écran d'authentification |
| `connection.*` | Connexion à la base de données |
| `boutique.*` | Gestion des boutiques |
| `transaction.*` | Gestion des transactions et statistiques associées |
| `locataires.*` | Gestion des locataires |
| `employer.*` | Gestion des employés |
| `reclamation.*` | Gestion des réclamations |
| `evenement.*` | Gestion des événements et du calendrier |
| `arduino.*` | Communication avec Arduino |
| `smsmanager.*`, `advancedsmsmanager.*` | Gestion des SMS |
| `email.*`, `apihandler.*` | Services de communication et appels API |
| `*.ui` | Interfaces graphiques Qt Designer |
| `src.qrc`, `src/` | Ressources graphiques et icônes |

## Pré-requis

1. Windows 10 ou version ultérieure.
2. Qt 6 avec Qt Creator et un kit MinGW compatible.
3. Oracle Database XE installé et démarré.
4. Pilote Oracle ODBC configuré dans Windows.
5. Carte Arduino et pilote série, uniquement pour les fonctionnalités matérielles.
6. Les services externes utilisés par les modules SMS/e-mail/API, avec leurs paramètres configurés localement.

## Installation et compilation

```bash
git clone https://github.com/ihebjdey2/PFA_2eme_ESPRIT-Arduino-QT.git
cd PFA_2eme_ESPRIT-Arduino-QT
```

Ouvrir ensuite `sans_titre.pro` dans Qt Creator, sélectionner un kit Qt 6 compatible, puis :

1. Configurer le kit et le profil de compilation.
2. Vérifier la présence des modules Qt utilisés par le fichier `.pro`.
3. Configurer la connexion Oracle et les services externes dans l'environnement local.
4. Compiler puis lancer l'application.

Une compilation en ligne de commande peut être réalisée avec qmake et make selon l'environnement Qt installé :

```bash
qmake sans_titre.pro
make
```

## Configuration de la base de données

La connexion actuelle est centralisée dans `connection.cpp` et utilise le driver Qt `QODBC`. Avant le premier lancement, il faut :

- installer/configurer Oracle Database XE ;
- créer le schéma et l'utilisateur attendus par l'application ;
- vérifier le nom du service Oracle et la configuration du pilote ODBC ;
- adapter les paramètres de connexion à l'environnement local ;
- éviter de versionner des mots de passe ou des secrets réels.

Le dépôt contient des fichiers SQL de référence. Leur contenu doit être vérifié et adapté au schéma Oracle effectivement utilisé avant une initialisation de base de données en production.

## Intégration Arduino et services externes

Les fonctionnalités Arduino utilisent le port série configuré sur la machine d'exécution. Le port COM, le débit et le protocole doivent correspondre au firmware installé sur la carte.

Les paramètres SMS, e-mail et API doivent rester locaux. Il est recommandé d'utiliser des variables d'environnement ou un fichier de configuration ignoré par Git plutôt que d'inscrire des identifiants directement dans le code source.

## Structure du dépôt

```text
.
├── *.cpp / *.h       Sources C++
├── *.ui              Interfaces Qt Designer
├── src/              Icônes et ressources graphiques
├── src.qrc           Registre des ressources Qt
├── sans_titre.pro    Configuration qmake
├── SmartShop.sql     Scripts SQL de référence
└── README.md         Documentation du projet
```

Les répertoires de compilation, les fichiers générés par Qt Creator et les exports locaux sont exclus du contrôle de version par `.gitignore`.

## État du projet

Le projet constitue une base fonctionnelle de gestion commerciale et peut être enrichi par une configuration externalisée des secrets, une séparation plus stricte des couches métier et accès aux données, ainsi que l'ajout de tests automatisés.

## Contribution

1. Créer une branche dédiée : `git checkout -b feature/ma-fonctionnalite`.
2. Décrire clairement les changements effectués.
3. Tester la compilation et les fonctionnalités concernées.
4. Ouvrir une pull request avec un résumé et les étapes de validation.

## Licence

Aucune licence open source n'est actuellement déclarée. Le code reste soumis aux droits de ses auteurs tant qu'une licence n'a pas été ajoutée explicitement.

## Auteur

Projet de fin d'études — ESPRIT
Dépôt GitHub : [ihebjdey2/PFA_2eme_ESPRIT-Arduino-QT](https://github.com/ihebjdey2/PFA_2eme_ESPRIT-Arduino-QT)
