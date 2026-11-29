#pragma once 
#include "Manager.hpp"
#include <cmath>

enum LIBERTE{LIBRE = 0 , APPARIE = 1};
enum DIRECTION{HAUT = 0, BAS = 1, GAUCHE = 2, DROITE = 3};

class GRILLE {
    public:
    using Case = std::pair<Agent*, LIBERTE>;

    std::vector<std::vector<Case>> m_grille;
    std::pair<int, int> m_tailleGrille;

    GRILLE(const std::vector<Agent*>& agents) {
        tailleGrille(agents.size()), fillGrille(agents);
    }

    // Remplis les dimensions de la grille
    void tailleGrille(int _nbAgents);
    void fillGrille(const std::vector<Agent*>& agents);

    // Donne les directions des voisins libres
    std::vector<DIRECTION> voisinLibre(int _i, int _j);

    // Appelé à la fin de createPairs pour apparié les agents restants
    void createPairsAux(std::vector<std::pair<Agent*, Agent*>>& _res);

    // Donne des paires d'agents voisins
    std::vector<std::pair<Agent* , Agent*>> createPairs();

    // Remet tout les agents en LIBRE
    void resetGrille();
};

inline void GRILLE::tailleGrille(int _nbAgents){
    if (_nbAgents == 0){
        return;
    }

    int nbColonnes = static_cast<int>(std::ceil(std::sqrt(_nbAgents)));
    int nbLignes = 1 + (_nbAgents - 1) / nbColonnes;
    m_tailleGrille = std::make_pair(nbLignes, nbColonnes);
}

inline void GRILLE::fillGrille(const std::vector<Agent*>& _agents) {
    int nbLignes = m_tailleGrille.first;
    int nbColonnes = m_tailleGrille.second;
    // init la grille avec les bonnes dimensions et des cases vides
    m_grille.assign(nbLignes, std::vector<Case>(nbColonnes, {nullptr, LIBRE}));

    // Remplit avec les agents
    for (int i = 0; i < _agents.size(); ++i) {
        m_grille[i / nbColonnes][i % nbColonnes] = {_agents[i], LIBRE};
    }
}

inline std::vector<DIRECTION> GRILLE::voisinLibre(int _i, int _j) {
    std::vector<DIRECTION> res;
    if (_i - 1 >= 0 && m_grille[_i - 1][_j].first != nullptr && m_grille[_i - 1][_j].second == LIBRE) {
        res.push_back(HAUT);
    }
    if (_i + 1 < m_tailleGrille.first &&  m_grille[_i + 1][_j].first != nullptr && m_grille[_i + 1][_j].second == LIBRE) {
        res.push_back(BAS);
    }
    if (_j - 1 >= 0 && m_grille[_i][_j - 1].first != nullptr && m_grille[_i][_j - 1].second == LIBRE) {
        res.push_back(GAUCHE);
    }
    if (_j + 1 < m_tailleGrille.second && m_grille[_i][_j + 1].first != nullptr && m_grille[_i][_j + 1].second == LIBRE) {
        res.push_back(DROITE);
    }
    return res;
}

inline void GRILLE::createPairsAux(std::vector<std::pair<Agent*, Agent*>>& _res){
    // boucle sur la grille pour trouver les agents LIBRE et les apparier si possible
    for(int l = 0; l < m_tailleGrille.first; l++){
        for(int c = 0; c < m_tailleGrille.second; c++){
            std::vector<DIRECTION> voisins;
            if (m_grille[l][c].first != nullptr && m_grille[l][c].second == LIBRE && !(voisins = voisinLibre(l, c)).empty()) {
                Agent* agent1 = m_grille[l][c].first;
                m_grille[l][c].second = APPARIE;
                // on l'apparie avec un voisin aléatoire
                DIRECTION dir = voisins[std::rand() % voisins.size()];
                int nl = l;
                int nc = c;
                switch(dir) {
                    case HAUT: nl--; break;
                    case BAS: nl++; break;
                    case GAUCHE: nc--; break;
                    case DROITE: nc++; break;
                }
                Agent* agent2 = m_grille[nl][nc].first;
                m_grille[nl][nc].second = APPARIE;
                _res.push_back({agent1, agent2}); // on ajoute la paire à la liste des paires
            }
        }
    }
}

inline std::vector<std::pair<Agent* , Agent*>> GRILLE::createPairs() {
    std::vector<std::pair<Agent*, Agent*>> res;
    std::vector<DIRECTION> voisins;
    // On fait une boucle sur une valeur arbitraire dépendant des dimensions (choix débatable)
    for(int n = 0; n < m_tailleGrille.first * m_tailleGrille.second; n++){
        // On choisit un agent aléatoire dans la grille
        int l = std::rand() % m_tailleGrille.first;
        int c = std::rand() % m_tailleGrille.second;
        // On lui attribue un voisin aléatoire si possible et on l'apparie avec lui
        if (m_grille[l][c].first != nullptr && m_grille[l][c].second == LIBRE && !(voisins = voisinLibre(l, c)).empty()) {
            Agent* agent1 = m_grille[l][c].first;
            m_grille[l][c].second = APPARIE;
            DIRECTION dir = voisins[std::rand() % voisins.size()];
            int nl = l;
            int nc = c;
            switch(dir) {
                case HAUT: nl--; break;
                case BAS: nl++; break;
                case GAUCHE: nc--; break;
                case DROITE: nc++; break;
            }
            Agent* agent2 = m_grille[nl][nc].first;
            m_grille[nl][nc].second = APPARIE;
            res.push_back({agent1, agent2});
        }
    }
    // On appelle la fonction auxiliaire pour apparier les agents restants
    createPairsAux(res);
    return res;
}

inline void GRILLE::resetGrille(){
    for(std::vector<Case>& ligne : m_grille){
        for(Case& c : ligne){
            c.second = LIBRE;
        }
    }
}