#include <lucrare6/lock_partajat.hpp>

LockPartajat::LockPartajat(Mutex* pm) : mutexPtr_(pm, unlock) {
    lock(mutexPtr_.get());
}

long LockPartajat::numarProprietari() const {
    return mutexPtr_.use_count();
}
