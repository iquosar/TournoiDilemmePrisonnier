# Jeu du tee-shirt (HAI716I Projet 2, partie 2, sujet B)
 
Simulation d'une population d'agents qui doivent finir avec la même couleur de tee-shirt (rouge ou bleu), sans chef.
 
## Compiler et lancer
 
**Toutes les mesures d'un coup** (chaque expérience sur 100 graines de hasard, de 0 à 99) :
 
```bash
g++ -std=c++17 main_test.cpp -o test -DCHANCE_TETUS=0  && ./test | grep RESULTAT   # sans têtus
g++ -std=c++17 main_test.cpp -o test -DCHANCE_TETUS=X && ./test | grep RESULTAT   # X % de têtus
```
 
Le `grep` cache la ligne `rouges / bleus` affichée à la fin de chaque partie, c'était plus pratique car sinon nous changer le corps de certaines fonctions.
 
**Une seule partie, avec des paramètres choisis** (menu interactif) :
 
```bash
g++ -std=c++17 main.cpp -o prog && ./prog
```
 
Le menu demande la graine, le nombre d'agents de chaque règle, le voisinage, les gains et la mémoire.
 
## Paramètres
 
- 100 agents, 150 tours max (`MAX_TOURS` dans `Manager.hpp`). Une partie non convergée renvoie `-1`.
- Gains 1/1 par défaut, mémoire infinie (`-1`).
- 10 % de têtus par défaut (`CHANCE_TETUS`), modifiable à la compilation avec `-DCHANCE_TETUS=X`.
- La graine est fixée au début de chaque partie (`srand(seed)`) : reproductibilitée des résultats.
## Règles
 
- `MS` : majorité simple (cours)
- `PFRC` : plus forte récompense cumulée (cours)
- `RANDOM` : couleur au hasard (ajout)
- `LASTSHIRT` : copie la couleur du dernier partenaire (ajout)
- `TETU` : ne change jamais (étape 3)
## Modifications de l'étape 3
 
- Têtus : `TETU.hpp`, `CHANCE_TETUS`
- Mémoire : `tailleMemoire` dans `Agent.hpp`, réglée par le `Manager`
- Voisinage : `GRILLE.hpp`
- Gains asymétriques : `gainRouge` et `gainBleu` dans `Manager.hpp`