#pragma once
#include <lucrare6/mutex.hpp>
#include <memory>

class LockPartajat {
public:
    explicit LockPartajat(Mutex* pm);
    long numarProprietari() const;

private:
    std::shared_ptr<Mutex> mutexPtr_;
};
