#pragma once
#include <string>

class Bitmap {
public:
    explicit Bitmap(const std::string& continut);
    Bitmap(const Bitmap& other);
    ~Bitmap();
    const std::string& continut() const;

private:
    std::string continut_;
};
