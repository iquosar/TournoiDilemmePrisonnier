#include "Manager.hpp"
#include "MS.hpp"
#include <iostream>
#include <cstdlib>
#include "PFRC.hpp"
#include "RANDOM.hpp"
#include "LASTSHIRT.hpp"

int main(){
    std::srand(67);

    MS ms1 = MS();
    MS ms2 = MS();
    //PFRC a1, a2;
    RANDOM r1,r2;
    LASTSHIRT ls1,ls2;
    Manager man = Manager(std::vector<Agent*>{ &ms1, &ms2, &r1 ,&r2 , &ls1, &ls2});

    int tours = man.start();
    std::cout << "tours : " << tours << std::endl;

    return EXIT_SUCCESS;
}