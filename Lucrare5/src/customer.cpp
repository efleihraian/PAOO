#include <lucrare5/customer.hpp>
#include <iostream>

Customer::Customer() : nume_("anonim") {
    std::cout << "  [Customer] ctor implicit\n";
}

Customer::Customer(const std::string& nume) : nume_(nume) {}

Customer::Customer(const Customer& rhs) : nume_(rhs.nume_) {
    std::cout << "  [Customer] copy ctor\n";
}

Customer& Customer::operator=(const Customer& rhs) {
    std::cout << "  [Customer] operator=\n";
    nume_ = rhs.nume_;
    return *this;
}

void Customer::print() const {
    std::cout << nume_;
}

PriorityCustomer::PriorityCustomer(const std::string& nume, int prioritate)
    : Customer(nume), prioritate_(prioritate) {}

#ifdef UITA_BAZA
PriorityCustomer::PriorityCustomer(const PriorityCustomer& rhs)
    : prioritate_(rhs.prioritate_) {}

PriorityCustomer& PriorityCustomer::operator=(const PriorityCustomer& rhs) {
    prioritate_ = rhs.prioritate_;
    return *this;
}
#else
PriorityCustomer::PriorityCustomer(const PriorityCustomer& rhs)
    : Customer(rhs), prioritate_(rhs.prioritate_) {}

PriorityCustomer& PriorityCustomer::operator=(const PriorityCustomer& rhs) {
    Customer::operator=(rhs);
    prioritate_ = rhs.prioritate_;
    return *this;
}
#endif

void PriorityCustomer::print() const {
    std::cout << "PriorityCustomer ";
    Customer::print();
    std::cout << ", prioritate " << prioritate_ << '\n';
}
