#pragma once
#include <vector>
#include <string>


enum TSHIRT{ ROUGE = 0 , BLEU = 1};

class Agent{
public:
    TSHIRT m_currTShirt;
    int point;
    //la mémoire, -1 c'est infini.
    // c'est le manager qui attribut la mémoire voulu
    //avec infini à l'oirigine, ce qui signifie qur tout les agents ont la même mémoire.
    //Ce choix est honnêtement juste par practicité, déjà c'est pas spécialement dit qu'il faut 
    //une mémoire différente pour chaque agent, et en plus ça rendrait l'initialisation des agents
    // plus longue. Dans le doute, je rajoute une méthode pour changer la mémoire d'un agent.
    //On ne s'en servira pas dans le main. Mais ça permets de rendre ça possible
    //explicitement si c'est voulu.
    int tailleMemoire = -1;

    //t shirt vu jusque là
    std::vector<TSHIRT> memory;
    virtual void switchTshirt() = 0;
    virtual std::string name() = 0;

    void seeAndAdd(Agent* agentEnFace);
    std::pair<int,int> repartition();
    Agent(TSHIRT t):m_currTShirt(t), point(0) , memory({}) {}
    Agent():m_currTShirt(std::rand()%2 ? ROUGE : BLEU), point(0) , memory({}) {}
    std::string getTshirt();
    void setMemoire(int m) { tailleMemoire = m; };
};

inline std::pair<int,int> Agent::repartition(){
    std::pair<int,int> res = {0,0};
    for(TSHIRT t : memory) t == ROUGE ? res.first++ : res.second++;
    return res;
}

inline void Agent::seeAndAdd(Agent* agentEnFace){
    memory.push_back(agentEnFace->m_currTShirt);
    //Mémoire
    if (tailleMemoire >= 0 && memory.size() > (size_t)tailleMemoire)
        memory.erase(memory.begin());
}

inline std::string Agent::getTshirt(){
    return (m_currTShirt == ROUGE ? "ROUGE" : "BLEU");
}
