#pragma once 
#include "Manager.hpp"
#include <cmath>

enum LIBERTE{ LIBRE = 0 , APPARIE = 1};

class GRILLE {
    public:
    using Case = std::pair<Agent*, LIBERTE>;

    std::vector<std::vector<Case>> m_grille;
    std::pair<int, int> m_tailleGrille;

    GRILLE(const std::vector<Agent*>& agents) {
        tailleGrille(agents.size()), fillGrille(agents);
    }

    void tailleGrille(int nbAgents);
    void fillGrille(const std::vector<Agent*>& agents);
};

inline void GRILLE::tailleGrille(int nbAgents){
    if (nbAgents == 0){
        return;
    }

    int nbColonnes = static_cast<int>(std::ceil(std::sqrt(nbAgents)));
    int nbLignes = 1 + (nbAgents - 1) / nbColonnes;
    m_tailleGrille = std::make_pair(nbLignes, nbColonnes);
}

inline void GRILLE::fillGrille(const std::vector<Agent*>& agents) {
    int nbLignes = m_tailleGrille.first;
    int nbColonnes = m_tailleGrille.second;
    m_grille.assign(nbLignes, std::vector<Case>(nbColonnes, {nullptr, LIBRE}));

    for (int i = 0; i < agents.size(); ++i) {
        m_grille[i / nbColonnes][i % nbColonnes] = {agents[i], LIBRE};
    }
}
