#pragma once
#include "Agent.hpp"

class PFRC : public Agent{
public:
    int m_previousPts = 0;
    int m_ptsRouge = 0;
    int m_ptsBleu = 0;

    void switchTshirt() override {
        // si on gagne un point, on incrémente le compteur correspondant dans cette classe
        if(m_previousPts < point){ 
            (m_currTShirt == ROUGE)? m_ptsRouge++ : m_ptsBleu++;
        } else{
            (m_ptsRouge > m_ptsBleu)? m_ptsRouge-- : m_ptsBleu--;  
        }
        m_previousPts = point;
        // On change au t shirt qui nous a fait gagné le plus
        m_currTShirt = (m_ptsRouge > m_ptsBleu)? ROUGE : BLEU;
    }; 

    std::string name() override {return "Plus forte récompense cumulée";};
};