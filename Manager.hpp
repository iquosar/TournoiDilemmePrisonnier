#pragma once
#include <vector>
#include <algorithm>
#include <memory>
#include "Agent.hpp"
#include "TETU.hpp"
#include "GRILLE.hpp"
#include "MS.hpp"
#include "PFRC.hpp"
#include "RANDOM.hpp"
#include "LASTSHIRT.hpp"
#include "RANDOM.hpp"
#include <cstdlib>
#include <iostream>

#define MAX_TOURS 150
#ifndef CHANCE_TETUS
#define CHANCE_TETUS 10 // le pourcentage d'agents tetus
#endif

class Manager{
public:
    //forcément pair
    std::vector<Agent*> agents;
    std::vector<std::unique_ptr<Agent>> m_ptrAgents;
    int m_nbTours;

    std::vector<std::pair<Agent* , Agent*>> createPairs();
    void addPoints(std::vector<std::pair<Agent* , Agent*>> VectPairAgent);

    // Gains asymétrique
    int gainRouge = 1;
    int gainBleu = 1;
    int memoire = -1;

    bool memoireAppliquee = false;

    Manager(std::vector<Agent*> p_agents, int p_gainRouge, int p_gainBleu, int memoire = -1)
        : agents(p_agents), m_nbTours(0), gainRouge(p_gainRouge), gainBleu(p_gainBleu) {
        for (Agent* a : agents) a->tailleMemoire = memoire;
    }

    Manager(int p_gainRouge, int p_gainBleu, int p_memoire = -1)
    : agents(), m_ptrAgents(), m_nbTours(0),
      gainRouge(p_gainRouge), gainBleu(p_gainBleu), memoire(p_memoire) {}
    Manager(std::vector<Agent*> p_agents)
            : agents(p_agents), m_ptrAgents(), m_nbTours(0) {}
    Manager()
            : agents(), m_ptrAgents(), m_nbTours(0) {}

    int start(bool _voisinage);
    int start(bool _voisinage, int _seed, int _nbMS, int _nbPFRC, int _nbRANDOM, int _nbLASTSHIRT);

    std::pair<int,int> repartition();
    void jouerTour(const std::vector<std::pair<Agent*, Agent*>>& paires);

    void printAgents() const {
        for (const auto& agent : agents) {
            std::cout << "Agent: " << agent->name() << ", Points: " << agent->point << ", T-Shirt: " << agent->getTshirt() << std::endl;
        }
    }
};

inline std::vector<std::pair<Agent* , Agent*>> Manager::createPairs(){
    std::vector<Agent*> agentsCopy = agents;
    std::vector<std::pair<Agent*, Agent*>> res;
    const int size = agents.size();
    for(int i = size; i > 0; i--){
        std::pair<Agent*, Agent*> currPair;
        int indexChosen = std::rand() % i;
        currPair.first = agentsCopy[indexChosen];
        agentsCopy.erase(agentsCopy.begin() + indexChosen);             
        i--; 
        
        indexChosen = std::rand() % i;;
        currPair.second = agentsCopy[indexChosen];
        agentsCopy.erase(agentsCopy.begin() + indexChosen);    
        res.push_back(currPair);
    }
    return res;    
}

inline void Manager::addPoints(std::vector<std::pair<Agent* , Agent*>> VectPairAgent){
    for(std::pair<Agent*, Agent*> pair : VectPairAgent){
        if((pair.first)->m_currTShirt == (pair.second)->m_currTShirt){
            (pair.first) ->point += 1;
            (pair.second) ->point += 1;
        } 
        pair.first -> switchTshirt();
        pair.second -> switchTshirt();
    }

}

inline std::pair<int,int> Manager::repartition(){
    std::pair<int,int> res = {0,0};
    for(Agent* a : agents) a->m_currTShirt == ROUGE ? res.first++ : res.second++;
    return res;
}

inline void Manager::jouerTour(const std::vector<std::pair<Agent*, Agent*>>& paires){
    //pas sur de le mettre là, c'est pas beau de faire ça ici 
    //mais pour l'instant c'est ok 
    if (!memoireAppliquee) {
        for (Agent* a : agents) a->tailleMemoire = memoire;
        memoireAppliquee = true;
    }
    for (auto& [a, b] : paires) {
        a->seeAndAdd(b);
        b->seeAndAdd(a);
        //ajout du if pour le gain asymétrique
        if (a->m_currTShirt == b->m_currTShirt) {
            int g = (a->m_currTShirt == ROUGE) ? gainRouge : gainBleu;
            a->point += g;
            b->point += g;
        }
        // switch uniquement pour les agents appariés
        a->switchTshirt();
        b->switchTshirt();
    }
}

inline int Manager::start(bool _voisinage){
    for(Agent*& a : agents){
        if(std::rand() % 100 < CHANCE_TETUS){
            m_ptrAgents.push_back(std::make_unique<TETU>());
            a = m_ptrAgents.back().get();
        }
    }
    std::pair<int,int> pairTotal = repartition();
    GRILLE grille(agents);
    //std::cout << "avant while : " << pairTotal.first << " / " << pairTotal.second << std::endl;
    while(pairTotal.first != 0 && pairTotal.second != 0 && m_nbTours < MAX_TOURS){
        m_nbTours++;
        std::vector<std::pair<Agent* , Agent*>> currPair = _voisinage ? grille.createPairs() : createPairs();
        /*std::cout << "tour : " << m_nbTours << std::endl;
        for(std::pair<Agent* , Agent*> pa : currPair){
            std::cout << pa.first->getTshirt() << "|" << pa.second->getTshirt() << std::endl;
        }*/
        jouerTour(currPair);
        if(_voisinage) grille.resetGrille();
        pairTotal = repartition();
    }
    std::cout << pairTotal.first << " / " << pairTotal.second << std::endl;
    return (pairTotal.first == 0 || pairTotal.second == 0) ? m_nbTours : -1;
}

inline int Manager::start(bool _voisinage, int _seed, int _nbMS, int _nbPFRC, int _nbRANDOM, int _nbLASTSHIRT){
    std::srand(_seed);
    for(int i = 0; i < _nbMS; i++){
        m_ptrAgents.push_back(std::make_unique<MS>());
        agents.push_back(m_ptrAgents.back().get());
    }
    for(int i = 0; i < _nbPFRC; i++){
        m_ptrAgents.push_back(std::make_unique<PFRC>());
        agents.push_back(m_ptrAgents.back().get());
    }
    for(int i = 0; i < _nbRANDOM; i++){
        m_ptrAgents.push_back(std::make_unique<RANDOM>());
        agents.push_back(m_ptrAgents.back().get());
    }
    for(int i = 0; i < _nbLASTSHIRT; i++){
        m_ptrAgents.push_back(std::make_unique<LASTSHIRT>());
        agents.push_back(m_ptrAgents.back().get());
    }
    return start(_voisinage);
}

