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

    Agent(): point(0) , memory({}) {}
};