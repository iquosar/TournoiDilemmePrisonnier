#include "Manager.hpp"
#include <iostream>
#include <cstdlib>

int main(){
    
    Manager man = Manager();

    int seed = 42;
    int nbMS = 10;
    int nbPFRC = 10;
    int nbRANDOM = 10;
    int nbLASTSHIRT = 10;
    bool voisinage;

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
