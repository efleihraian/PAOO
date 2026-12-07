#pragma once
#include <tema3/forma.hpp>
#include <tema3/punct.hpp>
#include <cstddef>
#include <initializer_list>
#include <ostream>
#include <string>

namespace geometrie {

// detine un vector de varfuri alocat pe heap => regula celor cinci
class Poligon : public Forma {
public:
    explicit Poligon(const std::string& eticheta);
    Poligon(const std::string& eticheta, std::initializer_list<Punct> varfuri);

    Poligon(const Poligon& other);
    Poligon(Poligon&& other) noexcept;

    Poligon& operator=(const Poligon& rhs);       // copy assignment
    Poligon& operator=(Poligon&& rhs) noexcept;   // move assignment

    ~Poligon() override;

    double arie() const override;
    double perimetru() const override;
    std::string nume() const override;
    void scaleaza(double factor) override;

    std::size_t numarVarfuri() const { return n_; }

    Punct& operator[](std::size_t i);
    const Punct& operator[](std::size_t i) const;
    Poligon& operator+=(const Punct& varf);   // adauga un varf
    bool operator==(const Poligon& other) const;
    bool operator!=(const Poligon& other) const;

    friend std::ostream& operator<<(std::ostream& os, const Poligon& p);

private:
    Punct* varfuri_;
    std::size_t n_;
};

}
