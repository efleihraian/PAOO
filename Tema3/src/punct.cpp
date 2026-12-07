#include <tema3/punct.hpp>
#include <cmath>

// namespace geometrie e redeschis in fiecare .cpp: e acelasi namespace
namespace geometrie {

Punct::Punct(double x, double y) : x_(x), y_(y) {}

Punct Punct::operator+(const Punct& p) const {
    return Punct(x_ + p.x_, y_ + p.y_);
}

Punct Punct::operator-(const Punct& p) const {
    return Punct(x_ - p.x_, y_ - p.y_);
}

Punct Punct::operator-() const {
    return Punct(-x_, -y_);
}

Punct Punct::operator*(double k) const {
    return Punct(x_ * k, y_ * k);
}

Punct& Punct::operator+=(const Punct& p) {
    x_ += p.x_;
    y_ += p.y_;
    return *this;
}

bool Punct::operator==(const Punct& p) const {
    return x_ == p.x_ && y_ == p.y_;
}

bool Punct::operator!=(const Punct& p) const {
    return !(*this == p);
}

Punct operator*(double k, const Punct& p) {
    return Punct(k * p.x_, k * p.y_);
}

std::ostream& operator<<(std::ostream& os, const Punct& p) {
    return os << '(' << p.x_ << ", " << p.y_ << ')';
}

double distanta(const Punct& a, const Punct& b) {
    Punct d = b - a;
    return std::sqrt(d.x() * d.x() + d.y() * d.y());
}

}
