#pragma once
#include <string>

namespace geometrie {

// interfata: doar functii pur virtuale si destructor virtual
class IForma {
public:
    virtual double arie() const = 0;
    virtual double perimetru() const = 0;
    virtual std::string nume() const = 0;
    virtual ~IForma() {}
};

}
