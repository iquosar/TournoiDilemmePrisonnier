#pragma once
#include <vector>
#include "Agent.hpp"

#include <cstdlib>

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
    std::vector<std::pair<Agent*, Agent*>> res;
    static int size = agents.size();
    int currSize = size;
    for(int i = 0; i < size; i += 2, currSize--){
        std::pair<Agent*, Agent*> currPair;
        int indexChosen = std::rand() % currSize;;
        currPair.first = agents[indexChosen];
        currSize--; 
        indexChosen = std::rand() % currSize;;
        currPair.second = agents[indexChosen];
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
