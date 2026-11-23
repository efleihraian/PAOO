#include <lucrare6/lock.hpp>

Lock::Lock(Mutex* pm) : mutexPtr_(pm) {
    lock(mutexPtr_);
}

Lock::~Lock() {
    unlock(mutexPtr_);
}
