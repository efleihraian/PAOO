#pragma once
#include <tema3/iforma.hpp>
#include <tema3/iscalabil.hpp>
#include <string>

namespace geometrie {

// clasa abstracta: arie, perimetru, nume si scaleaza raman pur virtuale
class Forma : public IForma, public IScalabil {
public:
    explicit Forma(const std::string& eticheta);

    const std::string& eticheta() const { return eticheta_; }

    virtual void descrie() const;   // virtuala, cu implementare implicita

protected:
    std::string eticheta_;
};

}
