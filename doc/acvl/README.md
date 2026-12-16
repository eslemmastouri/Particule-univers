# ACVL – Analyse a posteriori 

Diagrammes PlantUML du projet *Simulation de particules* (Ali Boughazi, Islem Mastouri).
Ils ont été établis à partir du code (`include/`, `src/`, `demo/bassine.cxx`, `test/`).

| Question | Fichier | Contenu |
| --- | --- | --- |
| Q4 | `q4_cas_utilisation.puml` | Vue globale : configuration, simulation, sauvegarde VTK, visualisation Paraview, démonstrations annexes, tests. |
| Q4 | `q4_cas_utilisation_simulation.puml` | Raffinement du cas « Faire évoluer la simulation » (include / extend selon les conditions aux limites). |
| Q5 | `q5_sequence_bassine.puml` | Scénario complet de `demo/bassine.cxx` : construction, configuration, équilibrage avec thermostat, ajout de la goutte, collision, export VTK. |
| Q5 | `q5_sequence_pas_de_temps.puml` | Détail de `Univers::evoluer(dt)` : positions, bords, cellules, forces de Lennard-Jones, vitesses. |
| Q6 | `q6_transitions_particule.puml` | Cycle de vie d'une particule (réflexion, périodicité, absorption). |
| Q6 | `q6_transitions_univers.puml` | États d'un univers (construction, prêt, pas de temps, erreur). |
| Q7 | `q7_classes_analyse.puml` | Classes d'analyse stéréotypées entité / contrôle / interface. |

## Génération des images

```bash
# avec le jar officiel (Java + Graphviz requis)
java -jar plantuml.jar -charset UTF-8 -tpng *.puml
java -jar plantuml.jar -charset UTF-8 -tsvg *.puml
```

Autres possibilités : l'extension PlantUML de VS Code (Alt+D pour l'aperçu),
ou le serveur en ligne https://www.plantuml.com/plantuml.

## Choix d'analyse

- **Acteurs** : l'utilisateur lance les programmes de démonstration ; le développeur
  exécute les tests ; Paraview et gnuplot sont des acteurs secondaires (systèmes externes).
- **Classes de contrôle** : dans le code, l'intégration de Verlet, le calcul des forces,
  la gestion des cellules, des bords et le thermostat sont des méthodes de `Univers`.
  Le modèle d'analyse les présente comme des responsabilités distinctes, ce qui fait
  apparaître qu'`Univers` concentre plusieurs rôles (piste de refactorisation possible).
- **Bord / ConditionLimite** : le code stocke deux vecteurs `conditionsInferieures` et
  `conditionsSuperieures` ; l'analyse les modélise par une entité *Bord* (2 par axe,
  donc 2 à 6 selon la dimension).
- **Cellule ↔ Particule** : la cellule ne stocke que des indices ; c'est une agrégation
  (la cellule ne possède pas la particule), alors que l'univers compose les particules.
- **Réflexion potentielle** : force de paroi répulsive de type Lennard-Jones miroir ;
  si la particule franchit quand même le bord, elle est réfléchie comme en réflexion dure.
