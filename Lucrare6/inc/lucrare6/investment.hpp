#pragma once
#include <string>

class Investment {
public:
    explicit Investment(const std::string& nume);
    ~Investment();
    void print() const;

private:
    std::string nume_;
};

Investment* createInvestment(const std::string& nume);
