#pragma once
#include "Agent.hpp"

class LASTSHIRT : public Agent{
public:
    void switchTshirt() override {
        m_currTShirt = memory.back();
    }  
    std::string name() override {return "Dernier T-shirt";};

};