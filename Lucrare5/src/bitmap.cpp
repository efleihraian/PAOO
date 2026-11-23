#include <lucrare5/bitmap.hpp>
#include <iostream>

Bitmap::Bitmap(const std::string& continut) : continut_(continut) {
    std::cout << "  [Bitmap " << continut_ << "] ctor\n";
}

Bitmap::Bitmap(const Bitmap& other) : continut_(other.continut_) {
    std::cout << "  [Bitmap " << continut_ << "] copiere\n";
}

Bitmap::~Bitmap() {
    std::cout << "  [Bitmap " << continut_ << "] dtor\n";
    continut_ = "<distrus>";
}

const std::string& Bitmap::continut() const {
    return continut_;
}
