#pragma once
#include "Agent.hpp"

class MS : public Agent{
public:
    void switchTshirt() override {
        std::pair<int,int> rep = repartition();
        if (rep.first > rep.second) m_currTShirt = ROUGE;
        else if (rep.second > rep.first) m_currTShirt = BLEU;
}
    std::string name() override {return "Majorité simple";};

};