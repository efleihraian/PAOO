#include <tema3/cerc.hpp>
#include <iostream>

static const double PI = 3.14159265358979323846;

namespace geometrie {

Cerc::Cerc(const std::string& eticheta, const Punct& centru, double raza)
    : Forma(eticheta), centru_(centru), raza_(raza) {}

double Cerc::arie() const {
    return PI * raza_ * raza_;
}

double Cerc::perimetru() const {
    return 2 * PI * raza_;
}

std::string Cerc::nume() const {
    return "Cerc";
}

void Cerc::scaleaza(double factor) {
    raza_ *= factor;
}

void Cerc::descrie() const {
    Forma::descrie();   // versiunea din clasa de baza, apelata explicit
    std::cout << "  [Cerc::descrie] centru " << centru_ << ", raza " << raza_ << '\n';
}

}
