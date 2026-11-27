#pragma once
#include "Agent.hpp"

class RANDOM : public Agent{
public:
    void switchTshirt() override {
        int alea = std::rand() % 2;
        if (alea == 0) m_currTShirt = ROUGE;
        else BLEU;
}
    std::string name() override {return "Aléatoire";};

};