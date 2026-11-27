#include "Manager.hpp"
#include "MS.hpp"
#include <iostream>

int main(){
    MS ms1 = MS();
    MS ms2 = MS();
    MS ms3 = MS();
    MS ms4 = MS();
    Manager man = Manager(std::vector<Agent*>{&ms1,&ms2,&ms3,&ms4});
    
    std::vector<std::pair<Agent*, Agent*>> pairs = man.createPairs();
    
    std::cout << pairs.size() << std::endl;

    return EXIT_SUCCESS;
}