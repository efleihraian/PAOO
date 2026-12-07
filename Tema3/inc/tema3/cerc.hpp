#pragma once
#include <tema3/forma.hpp>
#include <tema3/punct.hpp>
#include <string>

namespace geometrie {

class Cerc : public Forma {
public:
    Cerc(const std::string& eticheta, const Punct& centru, double raza);

    double arie() const override;
    double perimetru() const override;
    std::string nume() const override;
    void scaleaza(double factor) override;
    void descrie() const override;

private:
    Punct centru_;
    double raza_;
};

}
