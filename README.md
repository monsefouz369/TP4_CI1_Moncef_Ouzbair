# TP 4 · Gestion d’un parc informatique

**Moncef Ouzbair** · CI 1 · 2026-2027  
Programmation C Avancée et Complexité · Pr Yassine AITAMAR

Application console en C++17 pour inventorier des postes, des serveurs et des équipements réseau. Elle sépare le coût d’acquisition du budget annuel de maintenance. Le menu et les messages de validation sont en français.

[Rapport PDF](docs/Rapport_TP.pdf) · [Rapport Markdown](docs/Rapport_TP.md) · [Conception](docs/conception.txt) · [Diagramme UML](docs/diagramme_classes.png) · [Source PlantUML](docs/diagramme_classes.puml)

## Démarrage

Ouvrir le dossier qui contient `main.cpp`. Utiliser G++ avec prise en charge du C++17. La compilation directe ne nécessite aucune bibliothèque externe.

```sh
g++ -std=c++17 -Wall -Wextra -Wpedantic *.cpp -o gestion_parc
./gestion_parc --test
./gestion_parc
```

Sous PowerShell, utiliser `.\gestion_parc.exe --test` puis `.\gestion_parc.exe`. Si le terminal ne développe pas le motif `*.cpp`, utiliser le Makefile.

| Opération | Windows avec MinGW | Linux avec GNU Make |
|---|---|---|
| Compiler | `mingw32-make` | `make` |
| Contrôler | `mingw32-make test` | `make test` |
| Lancer | `mingw32-make run` | `make run` |
| Nettoyer | `mingw32-make clean` | `make clean` |

### Visual Studio Code

Ouvrir le dossier avec `code .`. L’extension Microsoft C/C++ assure le débogage. La configuration Windows utilise MinGW dans `C:/mingw64/bin` et `mingw32-make` sur le PATH. Si MinGW est ailleurs, adapter les chemins du compilateur et de GDB dans `.vscode/`.

- **Ctrl+Maj+B** compile les fichiers modifiés avec les symboles de débogage.
- **Terminal > Exécuter la tâche** donne accès au menu et aux tests.
- **F5** démarre la configuration sélectionnée, « Déboguer le menu » ou « Déboguer les tests ».

## Démonstration en deux minutes

Chaque exécution repart de six appareils en service. Les modifications restent en mémoire jusqu’à la fermeture.

1. Afficher l’inventaire avec **1**. Chercher un ID avec **3** ou la série `CSCO-09` avec **4**.
2. Avec **6**, affecter le poste 1 à un utilisateur. Avec **7**, placer le serveur 3 en maintenance (choix 2).
3. Avec **7**, réformer le commutateur 5 (choix 3 puis confirmation 1). Le filtre **2**, état 1, affiche les ID 1, 2, 4 et 6.
4. Consulter le bilan avec **8**. Supprimer le poste 2 avec **9**, confirmer et comparer avec **8**.
5. Avec **5**, essayer une série déjà utilisée puis une nouvelle série. Quitter avec **0**.

## Résultats reproductibles

| Étape de `--test` | Objets en mémoire | Achat (DH) | Maintenance annuelle (DH) |
|---|---:|---:|---:|
| Chargement | 6 | 144 000 | 12 975 |
| Après réforme du réseau 5 | 6 | 144 000 | 11 195 |
| Après suppression du poste 2 | 5 | 135 000 | 10 745 |

Le mode `--test` s’arrête au premier échec avec le code 1. Les 49 contrôles couvrent notamment l’identité, les exceptions, la copie, les seuils tarifaires et la destruction. Huit essais supplémentaires du menu ont été réalisés avec des entrées redirigées. Les lignes « Entrées successives » indiquent les valeurs séparées par `|`.

- [Sortie du scénario automatisé](captures/tests.txt) et [traces du menu](captures/menu.txt)
- [Extrait de l’inventaire](captures/inventaire.png) et [bilans avant et après suppression](captures/bilan.png)

## Organisation

Les cinq couples `.h` et `.cpp` isolent la base abstraite, les trois types concrets et le gestionnaire. Le vecteur de `std::unique_ptr<Equipement>` possède les appareils. Les pointeurs de recherche sont empruntés et deviennent invalides à la suppression de la fiche. La série est immuable. Une copie conserve la série et prend un nouvel ID. Les identifiants attribués aux candidats refusés ne sont pas recyclés.

![Relations entre les classes](docs/diagramme_classes.png)
