#include <tema3/poligon.hpp>
#include <algorithm>
#include <cmath>
#include <iostream>
#include <utility>

namespace geometrie {

Poligon::Poligon(const std::string& eticheta)
    : Forma(eticheta), varfuri_(nullptr), n_(0) {}

Poligon::Poligon(const std::string& eticheta, std::initializer_list<Punct> varfuri)
    : Forma(eticheta), varfuri_(new Punct[varfuri.size()]), n_(varfuri.size()) {
    std::copy(varfuri.begin(), varfuri.end(), varfuri_);
}

Poligon::Poligon(const Poligon& other)
    : Forma(other),
      varfuri_(other.n_ ? new Punct[other.n_] : nullptr),
      n_(other.n_) {
    std::copy(other.varfuri_, other.varfuri_ + n_, varfuri_);
    std::cout << "  Poligon: copy ctor ('" << eticheta_ << "', " << n_ << " varfuri)\n";
}

Poligon& Poligon::operator=(const Poligon& rhs) {
    std::cout << "  Poligon: copy operator= (copiere profunda, " << rhs.n_ << " varfuri)\n";
    // intai copiem, apoi stergem: corect si pentru atribuirea catre sine
    Punct* nou = rhs.n_ ? new Punct[rhs.n_] : nullptr;
    std::copy(rhs.varfuri_, rhs.varfuri_ + rhs.n_, nou);
    Forma::operator=(rhs);   // si partea din clasa de baza
    delete[] varfuri_;
    varfuri_ = nou;
    n_ = rhs.n_;
    return *this;
}

Poligon::Poligon(Poligon&& other) noexcept
    : Forma(std::move(other)), varfuri_(other.varfuri_), n_(other.n_) {
    other.varfuri_ = nullptr;
    other.n_ = 0;
    std::cout << "  Poligon: move ctor (preia " << n_ << " varfuri)\n";
}

Poligon& Poligon::operator=(Poligon&& rhs) noexcept {
    std::cout << "  Poligon: move operator= (preia " << rhs.n_ << " varfuri)\n";
    if (this != &rhs) {
        delete[] varfuri_;
        varfuri_ = rhs.varfuri_;
        n_ = rhs.n_;
        rhs.varfuri_ = nullptr;   // sursa ramane goala, dar valida
        rhs.n_ = 0;
        Forma::operator=(std::move(rhs));
    }
    return *this;
}

Poligon::~Poligon() {
    std::cout << "  ~Poligon ('" << eticheta_ << "', elibereaza " << n_ << " varfuri)\n";
    delete[] varfuri_;
}

double Poligon::arie() const {
    double s = 0.0;
    for (std::size_t i = 0; i < n_; ++i) {
        const Punct& a = varfuri_[i];
        const Punct& b = varfuri_[(i + 1) % n_];
        s += a.x() * b.y() - b.x() * a.y();
    }
    return std::fabs(s) / 2.0;
}

double Poligon::perimetru() const {
    if (n_ < 2) return 0.0;
    double p = 0.0;
    for (std::size_t i = 0; i < n_; ++i) {
        p += distanta(varfuri_[i], varfuri_[(i + 1) % n_]);
    }
    return p;
}

std::string Poligon::nume() const {
    switch (n_) {
    case 3:  return "Triunghi";
    case 4:  return "Patrulater";
    default: return "Poligon cu " + std::to_string(n_) + " varfuri";
    }
}

void Poligon::scaleaza(double factor) {
    for (std::size_t i = 0; i < n_; ++i) {
        varfuri_[i] = varfuri_[i] * factor;
    }
}

Punct& Poligon::operator[](std::size_t i) {
    return varfuri_[i];
}

const Punct& Poligon::operator[](std::size_t i) const {
    return varfuri_[i];
}

Poligon& Poligon::operator+=(const Punct& varf) {
    Punct* nou = new Punct[n_ + 1];
    std::copy(varfuri_, varfuri_ + n_, nou);
    nou[n_] = varf;
    delete[] varfuri_;
    varfuri_ = nou;
    ++n_;
    return *this;
}

bool Poligon::operator==(const Poligon& other) const {
    return n_ == other.n_ && std::equal(varfuri_, varfuri_ + n_, other.varfuri_);
}

bool Poligon::operator!=(const Poligon& other) const {
    return !(*this == other);
}

std::ostream& operator<<(std::ostream& os, const Poligon& p) {
    os << p.nume() << " '" << p.eticheta_ << "' {";
    for (std::size_t i = 0; i < p.n_; ++i) {
        os << (i ? ", " : "") << p.varfuri_[i];
    }
    return os << '}';
}

}
