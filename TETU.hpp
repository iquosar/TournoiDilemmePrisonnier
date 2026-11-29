#pragma once
#include "Agent.hpp"

class TETU : public Agent{
public:
    void switchTshirt() override {} // il switch pas quoi
    std::string name() override {return "Têtu";};
};