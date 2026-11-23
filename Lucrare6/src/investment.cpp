#include <lucrare6/investment.hpp>
#include <iostream>

Investment::Investment(const std::string& nume) : nume_(nume) {
    std::cout << "  [Investment " << nume_ << "] ctor\n";
}

Investment::~Investment() {
    std::cout << "  [Investment " << nume_ << "] dtor\n";
}

void Investment::print() const {
    std::cout << "Investment " << nume_ << '\n';
}

Investment* createInvestment(const std::string& nume) {
    return new Investment(nume);
}
