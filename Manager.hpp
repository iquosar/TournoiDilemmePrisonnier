#pragma once
#include <vector>
#include "Agent.hpp"

#include <cstdlib>
#include <iostream>

#define MAX_TOURS 150

class Manager{
public:
    //forcément pair
    std::vector<Agent*> agents;
    int m_nbTours;

    std::vector<std::pair<Agent* , Agent*>> createPairs();
    void addPoints(std::vector<std::pair<Agent* , Agent*>> VectPairAgent);

    // Gains asymétrique
    int gainRouge;
    int gainBleu;

    Manager(std::vector<Agent*> p_agents, int p_gainRouge = 1, int p_gainBleu = 1, size_t memoire = 0)
        : agents(p_agents), m_nbTours(0), gainRouge(p_gainRouge), gainBleu(p_gainBleu) {
        for (Agent* a : agents) a->tailleMemoire = memoire;
}
    int start();

    std::pair<int,int> repartition();
    void jouerTour(const std::vector<std::pair<Agent*, Agent*>>& paires);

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
    for (auto& [a, b] : paires) {
        a->seeAndAdd(b);
        b->seeAndAdd(a);
        //ajout du if pour le gain asymétrique
        if (a->m_currTShirt == b->m_currTShirt) {
            int g = (a->m_currTShirt == ROUGE) ? gainRouge : gainBleu;
            a->point += g;
            b->point += g;
        }
    }
    for (Agent* a : agents) a->switchTshirt();
}

inline int Manager::start(){
    std::pair<int,int> pairTotal = repartition();
    std::cout << "avant while : " << pairTotal.first << " / " << pairTotal.second << std::endl;
    while(pairTotal.first != 0 && pairTotal.second != 0 && m_nbTours < MAX_TOURS){
        m_nbTours++;
        std::vector<std::pair<Agent* , Agent*>> currPair = createPairs();
        std::cout << "tour : " << m_nbTours << std::endl;
        for(std::pair<Agent* , Agent*> pa : currPair){
            std::cout << pa.first->getTshirt() << "|" << pa.second->getTshirt() << std::endl;
        }
        jouerTour(currPair);
        pairTotal = repartition();
    }
    std::cout << pairTotal.first << " / " << pairTotal.second << std::endl;
    return (pairTotal.first == 0 || pairTotal.second == 0) ? m_nbTours : -1;
}

