#include "Manager.hpp"
#include "MS.hpp"
#include <iostream>
#include <cstdlib>

int main(){
    std::srand(42);

    MS ms1 = MS();
    MS ms2 = MS();
    MS ms3 = MS();
    MS ms4 = MS();
    Manager man = Manager(std::vector<Agent*>{&ms1, &ms2, &ms3, &ms4});

    int tours = man.start();
    std::cout << "tours : " << tours << std::endl;

    return EXIT_SUCCESS;
}