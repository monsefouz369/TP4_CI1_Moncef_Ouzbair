# Gestion d’un parc informatique

**TP 4 · Programmation C Avancée et Complexité**

Réalisé par Moncef Ouzbair  
Niveau CI 1  
Professeur Yassine AITAMAR  
Année universitaire 2026-2027  
C++17 · Visual Studio Code · GCC

## Introduction et cahier des charges

### Le besoin de la DSI

La direction des systèmes d’information d’une entreprise d’ingénierie suit son matériel à l’aide de tableaux et de scripts en C. Elle souhaite retrouver un appareil par son identifiant ou sa série, savoir qui utilise un poste et prévoir le coût annuel de maintenance. Une future catégorie, comme une imprimante réseau, doit pouvoir rejoindre le parc sans modifier son gestionnaire.

La difficulté tient au sens des opérations. Réformer un commutateur annule ses frais futurs et conserve son prix dans l’inventaire. Supprimer sa fiche retire aussi ce prix du total et détruit l’objet. Le scénario d’essai mesure séparément ces effets.

### Exigences et critères de validation

| Besoin | Choix retenu | Vérification |
|---|---|---|
| Traçabilité | ID automatique et série stable | Copie, doublon et recherches |
| Suivi du matériel | Trois états et une réforme définitive | Transitions autorisées et interdites |
| Prévision annuelle | Un calcul par catégorie | Six tarifs et cas aux seuils |
| Gestion du parc | Collection à propriétaire unique | Suppression et compteur final |
| Consultation | Menu en français et filtre par état | Contrôle des ID affichés |

### Périmètre et unités

Les données restent en mémoire pendant une exécution. Chaque lancement charge les six fiches de démonstration. Le mode --test exécute les contrôles dans un processus indépendant. Une série se compare caractère par caractère, en respectant la casse. Pour le réseau, le programme accepte les adresses de gestion IPv4 en notation décimale pointée.

> La section 5 du sujet exprime les suppléments en euros et la section 8.2 présente des montants en DH. Les calculs de ce rapport utilisent le dirham pour toutes les valeurs, avec les coefficients et seuils de la section 5. Aucune conversion de change n’est appliquée.

## Partie 1 · Du C modulaire aux objets

### 1.1 a · Représenter trois familles en C

Une structure Equipement peut réunir les champs communs, un discriminant enum Type et une union contenant les détails du poste, du serveur ou du réseau. L’union partage son emplacement mémoire entre les variantes. Une mauvaise correspondance entre le type et la variante lue peut produire une valeur incohérente ou conduire à déréférencer un pointeur invalide.

Trois structures séparées réduisent cette ambiguïté. Une collection hétérogène doit alors conserver un moyen fiable de retrouver le type. Avec des chaînes allouées, la copie superficielle d’un pointeur peut entraîner une double libération. Des fonctions de copie et de destruction documentées sont nécessaires.

### 1.1 b et c · Calcul, évolution et contrôle des écritures

Dans equipement.c, la fonction de coût reçoit un pointeur constant, renvoie zéro pour une réforme, puis sélectionne le tarif par un switch. Pour un onduleur, il faut compléter l’énumération, la variante et les traitements par type, notamment la saisie, le calcul et l’affichage. L’oubli d’une branche rend le comportement incomplet.

Une structure C publique permet de réécrire directement l’état. Une interface sur type opaque peut protéger ce champ en C. Dans la classe C++, le champ privé et l’interdiction d’affecter l’objet entier font de changerEtat le point de contrôle des transitions.

### 1.2 · Répartition des responsabilités

| Classe | Données propres | Services principaux |
|---|---|---|
| Equipement | ID, série, marque, modèle, année, prix, état, compteurs | Identité, cycle de vie, validation et fiche commune |
| PosteTravail | OS, RAM, utilisateur | Affectation, fiche et tarif du poste |
| Serveur | Cœurs, stockage, virtualisation | Fiche et tarif selon le processeur |
| EquipementReseau | Ports, débit, adresse IP | Validation IPv4, fiche et tarif réseau |
| ParcInformatique | Vecteur de pointeurs propriétaires | Ajout, recherche, retrait, filtre et totaux |

## Partie 1 · Diagramme de classes

### 1.3 · Composition et héritage public

![Diagramme UML du parc](diagramme_classes.png)

Le losange plein indique la propriété exclusive. Un équipement peut exister seul avant son insertion dans un parc. Les triangles pointent vers la classe de base. Le signe moins désigne un membre privé et le signe plus un service public.

La version PlantUML détaille les types, les constructeurs protégés et les opérations virtuelles pures. Les trois classes concrètes proposent les mêmes services de consultation et de calcul.

## Partie 2 · Encapsulation

### 2.1 · Des états explicites

L’énumération fortement typée EtatEquipement évite la conversion implicite en entier. La fonction etatToString fournit les libellés « En service », « En maintenance » et « Hors service ». Une valeur hors domaine déclenche std::invalid_argument.

| État actuel | Demande possible | Effet sur la maintenance |
|---|---|---|
| EN_SERVICE | Entretien ou réforme | Tarif normal jusqu’à la réforme |
| EN_MAINTENANCE | Remise en service ou réforme | Le tarif annuel reste dû |
| HORS_SERVICE | Aucune, même une nouvelle réforme | Zéro dans les trois catégories |

### 2.2 · Lire sans modifier

Chaque accesseur d’instance est const car il préserve l’état logique de l’objet. Une fonction qui reçoit une référence constante peut ainsi consulter l’ID, le prix ou la série. Le retour d’une chaîne par référence constante évite une copie et interdit sa modification par cette référence. Sa durée de validité reste liée à celle de l’objet.

Les mutateurs vérifient leurs données avant l’écriture. La marque et le modèle doivent contenir du texte. L’année doit être au moins égale à 1990 et le prix doit être fini et strictement positif. Une valeur invalide produit std::invalid_argument. Si l’objet est déjà réformé, changerEtat lève std::logic_error et laisse son état intact.

### 2.3 · Pourquoi exclure setId ?

Un invariant est une propriété qui doit rester vraie pendant la vie de l’objet. Un ID modifiable pourrait désigner un autre appareil ou entrer en collision avec un ID déjà utilisé. Le constructeur attribue donc l’identifiant une seule fois. Le numéro de série est également immuable afin de préserver l’unicité contrôlée à l’insertion.

> Dans la version finale, Equipement est abstraite. Deux postes concrets permettent de tester ses mécanismes communs. Le premier passe en maintenance, puis hors service. Le second, issu d’une copie, peut revenir en service indépendamment.

## Partie 3 · Cycle de vie et identité

### 3.1 et 3.2 · Deux compteurs distincts

prochainId commence à 1 et progresse à chaque attribution. Une copie reçoit une nouvelle valeur et conserve les autres caractéristiques. Un rejet peut donc laisser un intervalle dans la suite. Par exemple, la copie refusée comme doublon utilise l’ID 7 et le poste du test suivant reçoit l’ID 8.

nbEquipementsActifs commence à 0. Le constructeur de base l’incrémente après validation et le destructeur le décrémente. Il compte les objets vivants, y compris ceux qui sont hors service. Si la construction dérivée échoue après celle de la base, la destruction automatique de la partie déjà construite rétablit le compteur.

### 3.3 · Observation d’un bloc local

| Moment | Objets encore en mémoire | Compteur |
|---|---|---|
| Avant le bloc | Le parc de test est détruit | 0 |
| Dans le bloc | Un poste local, sa copie et un serveur dynamique | 3 |
| Après la sortie | Les objets locaux et le serveur sont détruits | 0 |

Le serveur est détenu par un std::unique_ptr<Equipement>. À la sortie du bloc, le pointeur propriétaire détruit le serveur. La copie et le poste initial sont ensuite détruits dans l’ordre inverse de leur construction. La même gestion automatique s’applique lorsqu’une exception quitte la portée.

### 3.4 · Liste d’initialisation et affectation

Les bases puis les membres sont construits avant l’entrée dans le corps du constructeur. Les membres suivent l’ordre de déclaration. La liste construit directement une chaîne avec sa valeur cible. Une affectation dans le corps intervient sur une chaîne déjà construite par défaut.

Deux cas exigent une initialisation dès la construction en l’absence d’initialiseur de membre. Un entier const tel que id ne peut recevoir une affectation ultérieure. Une référence doit être liée à son objet dès sa création. De même, chaque classe dérivée doit ici appeler explicitement le constructeur paramétré de la base, qui ne possède aucun constructeur par défaut.

## Partie 4 · Héritage et tarification

### 4.1 et 4.2 · Construction et affichage

Chaque classe dérivée initialise Equipement avec les données communes. Elle vérifie ensuite ses contraintes propres. La RAM, les cœurs, la capacité, les ports et le débit doivent être strictement positifs. L’OS et l’utilisateur ne peuvent être blancs. La valeur initiale « Non affecte » peut être remplacée par affecterUtilisateur.

Chaque redéfinition appelle Equipement::afficherInfos() puis complète la fiche. Pour le serveur, la capacité est indiquée en To et la virtualisation est affichée en clair. Pour le réseau, chaque octet de l’adresse IPv4 doit appartenir à l’intervalle de 0 à 255.

### 4.3 · Calcul annuel en DH

Avec P le prix d’achat, le coût vaut zéro dès la réforme. Sinon, les règles suivantes s’appliquent aussi pendant une maintenance. Les montants sont arrondis à deux décimales à l’affichage.

| Catégorie | Base | Majoration | Exemple contrôlé |
|---|---|---|---|
| Poste | 5 % de P | 25 DH si RAM > 32 Go | 14 000 × 0,05 + 25 = 725 |
| Serveur | 10 % de P | 15 DH par cœur au-delà de 16 | 65 000 × 0,10 + 16 × 15 = 6 740 |
| Réseau | 7 % de P | 5 DH par port si débit ≥ 10 Gbps | 22 000 × 0,07 + 48 × 5 = 1 780 |

> À 32 Go et à 16 cœurs, la majoration est nulle. À 10 Gbps, elle s’applique déjà. Le poste de 14 000 DH et 64 Go coûte donc 725 DH par an. Le montant de 950 DH de l’exemple indicatif ne suit pas la formule.

### 4.4 · Portée de protected

Un membre protégé est accessible dans la classe et dans ses dérivées selon les règles de l’héritage. Donner cet accès directement à l’état permettrait à une spécialisation de contourner la réforme définitive. Les données restent donc privées. Les constructeurs et la validation commune de texte sont protégés. Les accesseurs publics suffisent aux calculs.

## Partie 5 · Polymorphisme et propriété

### 5.1 · Le contrat d’un équipement

Les deux méthodes virtuelles pures calculerCoutMaintenance() et getCategorie() rendent Equipement abstraite. Le programme ne peut pas instancier un matériel générique sans catégorie. Le mot-clé override fait vérifier au compilateur la signature de chaque redéfinition. Un appel via Equipement* sélectionne la version du type réel.

### 5.2 · Destruction par la base

Le destructeur s’écrit virtual ~Equipement(). Le tilde est indispensable. L’écriture virtual Equipement() de la section 5.1 de l’exercice évoquerait un constructeur virtuel, interdit en C++.

Détruire un Serveur par un Equipement* dont le destructeur ne serait pas virtuel provoquerait ici un comportement indéfini. Le nettoyage des ressources dérivées pourrait être omis. Avec un destructeur virtuel, la destruction de la partie Serveur précède celle de la base, qui actualise le compteur.

### 5.3 · Services de ParcInformatique

| Opération | Contrat et effet |
|---|---|
| ajouterEquipement | Reçoit la propriété. Un pointeur nul lève une exception. Une série déjà présente entraîne un retour false et la destruction du candidat. |
| rechercherParId et rechercherParNumeroSerie | Renvoient un pointeur non propriétaire ou nullptr. Ne plus utiliser ce pointeur après le retrait de la fiche ou la destruction du parc. |
| supprimerEquipement | Efface le propriétaire trouvé et renvoie true. Un ID absent donne false. |
| afficherInventaire et afficherParEtat | Parcourent le vecteur et délèguent chaque fiche retenue à son type réel. |
| Totaux | Additionnent les achats, puis les coûts annuels calculés par liaison dynamique lors d’un parcours séparé. |

### 5.4 · Principe ouvert/fermé

Une classe ImprimanteReseau dérivée d’Equipement définirait sa catégorie, sa fiche et son tarif. Il faudrait ajouter sa saisie au menu et ses tests. Le gestionnaire accepte déjà un pointeur sur la base et conserve ses algorithmes sans modification.

## Partie 6 · Organisation et exécution

### Architecture des fichiers

| Emplacement | Rôle |
|---|---|
| Equipement.h et .cpp | Énumération, identité, règles communes et compteur |
| PosteTravail, Serveur, EquipementReseau | Un couple .h et .cpp par spécialisation |
| ParcInformatique.h et .cpp | Stockage, recherche et traitements collectifs |
| main.cpp | Jeu initial, saisies, menu et contrôles automatisés |
| Makefile et .vscode/ | Compilation séparée, tâches et débogage GDB |
| docs/ et captures/ | Conception, diagramme, rapport et traces reproductibles |
| README.md et .gitignore | Guide de lancement et exclusion des fichiers de construction |

### 6.1 · Protocole de validation

Depuis la racine du projet, compiler toutes les unités de traduction puis lancer le scénario automatisé. Sous PowerShell, le programme peut aussi être appelé par son nom complet .\gestion_parc.exe avec l’option --test.

```sh
g++ -std=c++17 -Wall -Wextra -Wpedantic *.cpp -o gestion_parc
./gestion_parc --test
./gestion_parc
```

La compilation directe avec G++ 16.2.0 sous Windows a produit un exécutable sans avertissement. La compilation séparée avec mingw32-make a permis de relancer les contrôles. GDB a atteint le point d’arrêt dans main puis signalé une fin normale.

### Menu interactif

Le programme lit une ligne complète pour chaque réponse. Il accepte la virgule décimale, refuse les suffixes non numériques et intercepte les erreurs de saisie. Une confirmation précède la réforme ou la suppression. Une fin de flux pendant un ajout quitte le menu sans enregistrer de fiche partielle.

## Partie 6 · Résultats des tests

### 6.1 · Inventaire après les changements d’état

Le parc accepte six appareils et refuse la copie de série DELL-001. Le poste 1 est confié à Yasmine El Idrissi. Le serveur 3 passe en maintenance et le commutateur 5 est réformé. Le filtre « En service » renvoie les identifiants 1, 2, 4 et 6.

| ID et modèle | Paramètre | État | Achat (DH) | Annuel (DH) |
|---|---|---|---|---|
| 1 · Latitude 5540 | 64 Go | En service | 14 000 | 725 |
| 2 · ThinkPad E14 | 32 Go | En service | 9 000 | 450 |
| 3 · ProLiant DL380 | 32 cœurs | En maintenance | 65 000 | 6 740 |
| 4 · PowerEdge R350 | 8 cœurs | En service | 30 000 | 3 000 |
| 5 · Catalyst 9300 | 10 Gbps | Hors service | 22 000 | 0 |
| 6 · Instant On 1930 | 1 Gbps | En service | 4 000 | 280 |

### Effets de la réforme et du retrait

| Opération achevée | Objets | Achat (DH) | Entretien annuel (DH) |
|---|---|---|---|
| Chargement initial | 6 | 144 000 | 12 975 |
| Réforme du commutateur 5 | 6 | 144 000 | 11 195 |
| Suppression du poste 2 | 5 | 135 000 | 10 745 |

La réforme économise 1 780 DH par an. La suppression suivante soustrait 9 000 DH du total des achats et 450 DH du budget annuel. Une seconde demande de suppression du même poste renvoie false.

### Couverture et limites des essais

Les 49 contrôles de --test ont réussi. Huit scénarios de menu ont vérifié les recherches, l’ajout des trois catégories, l’affectation, les filtres, les annulations, les entrées invalides, la fin de flux et le retrait des six fiches. Les sorties intégrales figurent dans captures/tests.txt et captures/menu.txt.

Le compteur revient à zéro en fin de test. Cette observation confirme la destruction des équipements suivis. Elle ne mesure pas les autres allocations du processus.

## Partie 6 · Complexité algorithmique

### 6.2 a · Coût dans le pire des cas

Soit n le nombre de fiches. Le tableau suppose des séries de longueur bornée et des calculs tarifaires en temps constant. Le vecteur contient n pointeurs propriétaires et utilise un espace proportionnel à n pour les références stockées.

| Méthode | Pire cas | Justification |
|---|---|---|
| ajouterEquipement | O(n) | La série peut être absente. Chaque fiche doit alors être examinée. Une réallocation peut aussi déplacer n pointeurs. |
| rechercherParId | O(n) | Une absence ou une correspondance en fin de vecteur impose un parcours complet. |
| rechercherParNumeroSerie | O(n) | Comparaison successive des séries. Pour une longueur maximale L variable, la borne devient O(n × L). |
| supprimerEquipement | O(n) | Après la recherche, erase décale les pointeurs suivants pour conserver l’ordre. |
| calculerCoutTotalMaintenance | O(n) | Un appel virtuel et une addition par objet. La somme des achats a le même ordre de croissance. |

L’insertion en fin de vecteur seule coûte O(1) amorti. La vérification préalable de la série conserve un coût linéaire pour un ajout réussi. Répéter cette opération pour remplir un parc de n fiches distinctes demande donc un temps quadratique.

### 6.2 b · Parc de 500 000 équipements

Si la recherche par ID domine, une std::unordered_map<int, std::unique_ptr<Equipement>> donne un accès en O(1) en moyenne et O(n) au pire en cas de collisions. Un second index reliant la série à l’ID accélérerait aussi la détection des doublons. Les deux index doivent rester cohérents lors d’un ajout ou d’une suppression, au prix d’une mémoire supplémentaire.

### 6.2 c · Appel virtuel et parcours

Une implémentation courante sélectionne la fonction dans une table virtuelle à un emplacement connu. Cette sélection coûte O(1) par appel. Elle peut ajouter un coût constant d’indirection. La boucle visite toujours n objets. Son coût reste donc O(n) pour les trois tarifs étudiés.

## Partie 6 · Synthèse et conclusion

### 6.3 · Comparaison des deux architectures

**Sécurité des données**

- En C, une structure publique autorise la modification directe de son état.
- Un type opaque peut réserver les écritures aux fonctions du module.
- En C++, les champs privés et les méthodes validées imposent cette discipline.
- L’identité constante protège les recherches contre une réaffectation de l’ID.

**Lisibilité du code**

- Le C modulaire sépare clairement une interface de son implémentation.
- Les variantes d’une union exigent de vérifier le type à chaque lecture.
- En C++, chaque tarif se lit dans la classe du matériel concerné.
- Le gestionnaire exprime le parcours sans répéter les décisions de tarification.

**Gestion de la mémoire**

- En C, le contrat de chaque fonction doit préciser qui libère les données.
- Les sorties anticipées exigent une attention particulière au nettoyage.
- En C++, unique_ptr confie la destruction à un seul propriétaire.
- Un pointeur emprunté reste dangereux si sa cible vient d’être supprimée.

**Facilité d’évolution**

- Une nouvelle variante en C touche souvent plusieurs sélections par type.
- Des pointeurs de fonctions peuvent aussi organiser une répartition dynamique.
- L’interface abstraite C++ permet d’ajouter une classe sans modifier le parc.
- La saisie et les tests restent à adapter à chaque nouvelle catégorie.

### Conclusion générale

Les essais distinguent le suivi physique des appareils du calcul financier. Une réforme réduit la maintenance sans effacer le prix d’achat. Une suppression agit sur les deux totaux et sur le nombre d’objets. Le vecteur convient aux six fiches étudiées. Pour un parc de grande taille, la priorité serait d’indexer les recherches et de conserver les mêmes contrats de gestion.
