#pragma once
#include <string>

class Customer {
public:
    Customer();
    explicit Customer(const std::string& nume);
    Customer(const Customer& rhs);
    Customer& operator=(const Customer& rhs);
    void print() const;

private:
    std::string nume_;
};

class PriorityCustomer : public Customer {
public:
    PriorityCustomer(const std::string& nume, int prioritate);
    PriorityCustomer(const PriorityCustomer& rhs);
    PriorityCustomer& operator=(const PriorityCustomer& rhs);
    void print() const;

private:
    int prioritate_;
};
