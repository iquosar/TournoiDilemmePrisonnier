#pragma once
#include <vector>
#include <string>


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
    Agent(TSHIRT t):m_currTShirt(t), point(0) , memory({}) {}
    Agent():m_currTShirt(std::rand()%2 ? ROUGE : BLEU), point(0) , memory({}) {}
    std::string getTshirt();

};

inline std::pair<int,int> Agent::repartition(){
    std::pair<int,int> res = {0,0};
    for(TSHIRT t : memory) t == ROUGE ? res.first++ : res.second++;
    return res;
}

inline void Agent::seeAndAdd(Agent* agentEnFace){
    memory.push_back(agentEnFace->m_currTShirt);
}

inline std::string Agent::getTshirt(){
    return (m_currTShirt == ROUGE ? "ROUGE" : "BLEU");
}