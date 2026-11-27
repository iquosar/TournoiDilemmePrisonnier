#include <vector>
#include "Agent.hpp"

class Manager{
public:
    std::vector<Agent*> agents;

    std::vector<std::pair<Agent* , Agent*>> createPairs();
    void addPoints(std::vector<std::pair<Agent* , Agent*>>);
};

inline std::vector<std::pair<Agent* , Agent*>> Manager::createPairs(){
    
}

inline void Manager::addPoints(std::vector<std::pair<Agent* , Agent*>>){
}
