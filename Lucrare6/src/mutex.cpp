#include <lucrare6/mutex.hpp>
#include <iostream>

void lock(Mutex* pm) {
    pm->blocat = true;
    std::cout << "  [Mutex " << pm->nume << "] lock\n";
}

void unlock(Mutex* pm) {
    if (!pm->blocat) {
        std::cout << "  [Mutex " << pm->nume << "] EROARE: unlock pe un mutex deja deblocat\n";
        return;
    }
    pm->blocat = false;
    std::cout << "  [Mutex " << pm->nume << "] unlock\n";
}
