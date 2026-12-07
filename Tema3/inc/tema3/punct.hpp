#pragma once
#include <ostream>

namespace geometrie {

class Punct {
public:
    Punct(double x = 0.0, double y = 0.0);

    double x() const { return x_; }
    double y() const { return y_; }

    // operatori membri: operandul stang e *this
    Punct operator+(const Punct& p) const;
    Punct operator-(const Punct& p) const;
    Punct operator-() const;
    Punct operator*(double k) const;
    Punct& operator+=(const Punct& p);
    bool operator==(const Punct& p) const;
    bool operator!=(const Punct& p) const;

    // functii friend: operandul stang nu e Punct
    friend Punct operator*(double k, const Punct& p);
    friend std::ostream& operator<<(std::ostream& os, const Punct& p);

private:
    double x_;
    double y_;
};

double distanta(const Punct& a, const Punct& b);

}
