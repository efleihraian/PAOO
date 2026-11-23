#pragma once
#include <lucrare5/bitmap.hpp>
#include <string>

class Widget {
public:
    explicit Widget(const std::string& continut);
    Widget(const Widget& other);
    ~Widget();

    Widget& operator=(const Widget& rhs);
    Widget& operator+=(const Widget& rhs);

    void print() const;

private:
    Bitmap* pb_;
};
