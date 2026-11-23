#include <lucrare5/widget.hpp>
#include <iostream>

Widget::Widget(const std::string& continut) : pb_(new Bitmap(continut)) {}

Widget::Widget(const Widget& other) : pb_(new Bitmap(*other.pb_)) {}

Widget::~Widget() {
    delete pb_;
}

Widget& Widget::operator=(const Widget& rhs) {
#ifdef ATRIBUIRE_NAIVA
    delete pb_;
    pb_ = new Bitmap(*rhs.pb_);
#else
    Bitmap* vechi = pb_;
    pb_ = new Bitmap(*rhs.pb_);
    delete vechi;
#endif
    return *this;
}

Widget& Widget::operator+=(const Widget& rhs) {
    Bitmap* vechi = pb_;
    pb_ = new Bitmap(vechi->continut() + rhs.pb_->continut());
    delete vechi;
    return *this;
}

void Widget::print() const {
    std::cout << "Widget: " << pb_->continut() << '\n';
}
