#pragma once
#include <lucrare6/mutex.hpp>

class Lock {
public:
    explicit Lock(Mutex* pm);
    ~Lock();

#ifndef COPIERE_IMPLICITA
    Lock(const Lock&) = delete;
    Lock& operator=(const Lock&) = delete;
#endif

private:
    Mutex* mutexPtr_;
};
