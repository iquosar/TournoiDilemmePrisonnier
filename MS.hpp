#pragma once
#include "Agent.hpp"

class MS : public Agent{
public:
    void switchTshirt() override {
        std::pair<int,int> rep = repartition(); 
        //s'il y a plus/autant de rouge (gauche) que de bleu 
        if(rep.first >= rep.second) m_currTShirt == ROUGE;
        if(rep.second >= rep.first) m_currTShirt == BLEU;
    }; 
    std::string name(){return "Majorité simple";};

};