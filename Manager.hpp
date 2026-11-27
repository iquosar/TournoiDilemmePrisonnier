#include <vector>
#include "Agent.hpp"
#pragma once


class Manager{
public:
    //forcément pair
    std::vector<Agent*> agents;

    std::vector<std::pair<Agent* , Agent*>> createPairs();
    void addPoints(std::vector<std::pair<Agent* , Agent*>> VectPairAgent);
};

inline std::vector<std::pair<Agent* , Agent*>> Manager::createPairs(){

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
