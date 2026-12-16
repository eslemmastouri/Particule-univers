# Simulation de particules en C++

Le projet contient une bibliothèque de simulation de particules et des programmes de démonstration. Il permet de calculer des interactions gravitationnelles et de faire évoluer un système avec le schéma de Störmer-Verlet sous sa forme position-vitesse (Velocity Verlet).

## Fonctionnalités

- Représentation de vecteurs à trois dimensions et opérations vectorielles.
- Représentation de particules : masse, identifiant, catégorie, position, vitesse et force.
- Calcul des forces gravitationnelles par paires pour réduire le temps de calcul, avec une constante gravitationnelle fixée à 1.
- Intégration des positions et des vitesses avec Velocity Verlet.
- Regroupement des particules dans une classe `Univers`, avec les dimensions du domaine et une grille de cellules.
- Mesure du temps d'insertion de particules dans un `std::vector`.
- Tracé du potentiel de Lennard-Jones avec sciplot et gnuplot.

Dans l'état actuel, les cellules sont créées mais ne servent pas encore à sélectionner les interactions. Le rayon de coupure n'est pas appliqué au calcul des forces. Le potentiel de Lennard-Jones est tracé dans une démonstration indépendante ; la simulation utilise les forces gravitationnelles.

## Organisation du projet

| Emplacement | Contenu |
| --- | --- |
| `CMakeLists.txt` | Configuration générale de la compilation. |
| `include/` | En-têtes des classes et déclarations des fonctions. |
| `src/` | Implémentations et construction de la bibliothèque `simulation`. |
| `demo/` | Programmes exécutables : benchmark d'insertion et tracé du potentiel. |
| `test/` | Emplacement prévu pour les tests automatisés. (Pas encore fait) |
| `doc/` | Emplacement prévu pour la documentation et l'analyse du projet. |
| `third_party/sciplot/` | Bibliothèque sciplot fournie avec le projet. |
| `test2.txt` | Résultats de mesures d'insertion déjà effectuées. |
| `build/` | Fichiers de compilation générés localement, exclus du suivi Git. |
| `rapport.pdf` | Un rapport de l'état actuel du projet, ainsi que les réponses auex questions des TP non traitées dans le code. |

## Prérequis

- Un compilateur compatible avec C++17, par exemple GCC ou Clang.
- CMake, version 3.16 ou supérieure.
- Un outil de compilation compatible avec le générateur CMake choisi, par exemple Make.
- gnuplot, accessible dans le `PATH`, pour exécuter le programme `courbes`.

sciplot est fourni dans `third_party/sciplot/` et ne nécessite pas d'installation séparée pour compiler les démonstrations. L'affichage du graphique nécessite un terminal graphique gnuplot disponible ; l'export PDF nécessite un terminal PDF pris en charge par gnuplot.

## Compilation

Depuis la racine du projet :

```bash
mkdir -p build
cd build
cmake ..
make
```

La bibliothèque `simulation` et les exécutables `particules` et `courbes` sont construits dans `build/`. Les exécutables se trouvent dans son sous-dossier `demo/`.

Après une modification du code, relancer `make` depuis `build/`. Après une modification des fichiers CMake, relancer également `cmake ..`.


## Utilisation

Les commandes suivantes sont à exécuter depuis le dossier `build/`.

### Benchmark d'insertion

```bash
./demo/particules
```

Ce programme mesure le temps nécessaire pour construire et insérer des particules dans un `std::vector`. Les durées sont affichées en microsecondes. Les affichages sont effectués après la mesure du temps.

Les tailles sont définies dans `demo/main.cxx` par `N = 2^(3*k)`, pour `k` allant de 0 à 9. Le dernier cas contient 134 217 728 particules et demande plusieurs gigaoctets de mémoire, avec un surcoût pendant les réallocations du vecteur. Pour un essai rapide, remplacer la borne `k < 10` par `k < 7`, puis recompiler.

A noter que ceci n'est que pour le rendu intermédiare, et que des optimisations sont prévues pour le rendu final afin de réduire le temps d'éxécution considérablement.

Le programme actif ne lance pas de simulation gravitationnelle. Un exemple de système solaire est présent sous forme commentée dans `demo/main.cxx`.

### Tracé du potentiel de Lennard-Jones

```bash
./demo/courbes
```

Ce programme trace le potentiel de Lennard-Jones pour `epsilon = 1` et `sigma = 1`, affiche le graphique et l'enregistre dans `lennard_jones.pdf`. Le fichier est créé dans le répertoire depuis lequel le programme est lancé.

## Tests et documentation

Les dossiers `test/` et `doc/` sont préparés, mais aucun test automatisé n'est encore enregistré.

## Limites actuelles

- Le calcul des forces parcourt toutes les paires de particules et présente une complexité en O(N²), cela sera réduit lorsqu'on introduira le découpage d'espace et le rayon de coupure dans la version finale.
- Les cellules ne contiennent pas encore l'affectation des particules ni les relations de voisinage.
- Les singularités physiques (particules de masse nulle et particules de position confondues) ne sont pas prises en charge par les calculs actuels. Utiliser des masses strictement positives et des positions distinctes.
- Les forces initiales doivent être calculées avant le premier pas de Verlet, par `calculerForces()` ou `Univers::forcesInteraction()`.
- La méthode `setDimension()` ne reconstruit pas les longueurs du domaine ni les cellules. Conserver la dimension choisie lors de la construction de l'univers.

