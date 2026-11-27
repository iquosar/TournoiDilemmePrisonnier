#pragma once
#include "Agent.hpp"

class RANDOM : public Agent{
public:
    void switchTshirt() override {
        m_currTShirt = (std::rand() % 2)? ROUGE : BLEU;
}
    std::string name() override {return "Aléatoire";};

};