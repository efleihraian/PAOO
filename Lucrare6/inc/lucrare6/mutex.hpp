#pragma once
#include <string>

struct Mutex {
    std::string nume;
    bool blocat = false;
};

void lock(Mutex* pm);
void unlock(Mutex* pm);
