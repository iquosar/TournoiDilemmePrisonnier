#pragma once
#include <vector>
#include "Agent.hpp"

#include <cstdlib>
#include <iostream>

class Manager{
public:
    //forcément pair
    std::vector<Agent*> agents;

    std::vector<std::pair<Agent* , Agent*>> createPairs();
    void addPoints(std::vector<std::pair<Agent* , Agent*>> VectPairAgent);

    Manager(std::vector<Agent*> p_agents)
            : agents(p_agents) {}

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
        currPair.second = agents[indexChosen];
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
