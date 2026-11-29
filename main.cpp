#include "Manager.hpp"
#include <iostream>
#include <cstdlib>

int main(){

    int seed = 42;
    int nbMS = 10;
    int nbPFRC = 10;
    int nbRANDOM = 10;
    int nbLASTSHIRT = 10;
    bool voisinage;
    int gainRouge = 1;
    int gainBleu = 1;
    int memoire = -1;

    // mériterait d'être améliorer
    while(true){
        std::cout << "Entrez le seed (entier) : ";
        std::cin >> seed;
        std::cout << "Entrez le nombre d'agents MS : ";
        std::cin >> nbMS;
        std::cout << "Entrez le nombre d'agents PFRC : ";
        std::cin >> nbPFRC;
        std::cout << "Entrez le nombre d'agents RANDOM : ";
        std::cin >> nbRANDOM;
        std::cout << "Entrez le nombre d'agents LASTSHIRT : ";
        std::cin >> nbLASTSHIRT;
        std::cout << "Voulez-vous utiliser le voisinage ? (1 pour oui, 0 pour non) : ";
        std::cin >> voisinage;
        std::cout << "Entrez le gain ROUGE/ROUGE : ";
        std::cin >> gainRouge;
        std::cout << "Entrez le gain BLEU/BLEU : ";
        std::cin >> gainBleu;
        std::cout << "Entrez la taille de la mémoire (-1 pour infinie) : ";
        std::cin >> memoire;

        //nouveau Manager à chaque relance sinon les agents du run d'avant restent dedans
        Manager man(gainRouge, gainBleu, memoire);
        int tours = man.start(voisinage, seed, nbMS, nbPFRC, nbRANDOM, nbLASTSHIRT);
        std::cout << "tours : " << tours << std::endl;
        man.printAgents();
        std::cout << "Voulez-vous relancer le tournoi avec d'autres paramètres ? (1 pour oui, 0 pour non) : ";
        int relancer;
        std::cin >> relancer;
        if(!relancer) break;
    }

    return EXIT_SUCCESS;
}
