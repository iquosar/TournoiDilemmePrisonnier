#include "Manager.hpp"
#include <iostream>
#include <cstdlib>

int main(){
    std::srand(42);

    MS ms1 = MS();
    MS ms2 = MS();
    MS ms3 = MS();
    MS ms4 = MS();
    PFRC a1, a2, a3, a4;
    Manager man = Manager(std::vector<Agent*>{&a1, &a2, &a3, &a4, &ms1, &ms2, &ms3, &ms4});

    int tours = man.start(true);
    std::cout << "tours : " << tours << std::endl;

    man.printAgents();

    return EXIT_SUCCESS;
}
