#include <vector>
#include <string>
#pragma once


enum TSHIRT{ ROUGE = 0 , BLEU = 1};

class Agent{
public:
    TSHIRT m_currTShirt;
    int point;
    //t shirt vu jusque là
    std::vector<TSHIRT> memory;
    virtual void switchTshirt() = 0;
    virtual std::string name() = 0;

    void seeAndAdd(Agent* agentEnFace);
    std::pair<int,int> repartition();
    Agent(): point(0) , memory({}) {}
};

inline std::pair<int,int> Agent::repartition(){
    std::pair<int,int> res = {0,0};
    for(TSHIRT t : memory) t == ROUGE ? res.first++ : res.second++;
    return res;
}

inline void Agent::seeAndAdd(Agent* agentEnFace){
    memory.push_back(agentEnFace->m_currTShirt);
}
