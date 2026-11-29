// main pour les mesures : chaque expérience est lancée sur 100 graines de hasard (0 à 99)
// et on affiche juste un résumé par expérience (voir readme)
#include "Manager.hpp"
#include <iostream>
#include <string>

#define NB_GRAINES 100

/*
Comment lire un résultat, exemple :
RESULTAT MS | convergees : 100/100 | tours moyens : 25 | rouge gagne : 52/100
MS converge 100 fois 100 (les NB_GRAINES)
En 25 tours en moyenne
MS a convergé vers le rouge dans 52% des expériences.

*/




void experience(std::string nom, int nbMS, int nbPFRC, int nbRANDOM, int nbLASTSHIRT,
                bool voisinage, int gainRouge, int gainBleu, int memoire){
    
    int nbConvergees = 0;
    // que pour les parties qui convergent
    int totalTours = 0;   
    int nbRouge = 0;

    for(int seed = 0; seed < NB_GRAINES; seed++){
        // nouveau manager à chaque fois, sinon on garde les agents de la partie d'avant
        Manager man(gainRouge, gainBleu, memoire);
        int tours = man.start(voisinage, seed, nbMS, nbPFRC, nbRANDOM, nbLASTSHIRT);

        // start renvoie -1 si ça a pas convergé avant MAX_TOURS
        if(tours != -1){
            nbConvergees++;
            totalTours += tours;
            // si y'a plus aucun bleu c'est que rouge a gagné
            if(man.repartition().second == 0) nbRouge++;
        }
    }

    std::cout << "RESULTAT " << nom
              << " | convergees : " << nbConvergees << "/" << NB_GRAINES;
    //si pas de convergence, on s'arrete là
    if(nbConvergees > 0){
        std::cout << " | tours moyens : " << totalTours / nbConvergees
                  << " | rouge gagne : " << nbRouge << "/" << nbConvergees;
    }
    std::cout << std::endl;
}

int main(){
    // une ligne = une expérience, on change qu'un truc à la fois par rapport à MS / PFRC de base
    // pour savoir d'où vient la différence
    //          nom               MS  PFRC RAND LAST  grille gainR gainB memoire
    // étape 1 : les règles du cours
    experience("MS",              100, 0,   0,   0,   false, 1,    1,    -1);
    experience("PFRC",            0,   100, 0,   0,   false, 1,    1,    -1);

    // étape 2 : nos règles
    experience("RANDOM",          0,   0,   100, 0,   false, 1,    1,    -1);
    experience("LASTSHIRT",       0,   0,   0,   100, false, 1,    1,    -1);

    // Bonus : mélange : est-ce que deux règles différentes arrivent à se mettre d'accord ?
    experience("50 MS + 50 PFRC",        50,  50,  0,   0,   false, 1,    1,    -1);
    experience("50 MS + 50 PFRC grille", 50,  50,  0,   0,   true,  1,    1,    -1);

    // étape 3 : mémoire (-1 = infinie)
    experience("MS memoire 1",    100, 0,   0,   0,   false, 1,    1,    1);
    experience("MS memoire 5",    100, 0,   0,   0,   false, 1,    1,    5);
    experience("MS memoire 20",   100, 0,   0,   0,   false, 1,    1,    20);
    experience("PFRC memoire 5",  0,   100, 0,   0,   false, 1,    1,    5);

    // étape 3 : gains asymétriques, rouge rapporte plus
    experience("MS gains 2/1",    100, 0,   0,   0,   false, 2,    1,    -1);
    experience("PFRC gains 2/1",  0,   100, 0,   0,   false, 2,    1,    -1);
    experience("MS gains 10/1",   100, 0,   0,   0,   false, 10,   1,    -1);
    experience("PFRC gains 10/1", 0,   100, 0,   0,   false, 10,   1,    -1);

    // étape 3 : voisinage avec la grille de Sébastien
    experience("MS grille",       100, 0,   0,   0,   true,  1,    1,    -1);
    experience("PFRC grille",     0,   100, 0,   0,   true,  1,    1,    -1);

    return EXIT_SUCCESS;
}