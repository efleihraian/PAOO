#include <lucrare5/widget.hpp>
#include <lucrare5/customer.hpp>
#include <iostream>

int main() {
    std::cout << "\n===== ITEM 10: operator= returneaza o referinta la *this =====\n";

    std::cout << "\n1.Tipuri built-in\n";
    int x, y, z;
    x = y = z = 15;
    std::cout << "x = y = z = 15 => " << x << ' ' << y << ' ' << z << '\n';

    std::cout << "\n2.Widget: atribuire in lant\n";
    {
        Widget w1("A");
        Widget w2("B");
        Widget w3("C");
        std::cout << "-- w1 = w2 = w3;\n";
        w1 = w2 = w3;
        w1.print();
        w2.print();
        std::cout << "-- (w1 += w2) += w3;\n";
        (w1 += w2) += w3;
        w1.print();
        std::cout << "-- sfarsit bloc\n";
    }

    std::cout << "\n===== ITEM 11: atribuirea catre sine in operator= =====\n";

    std::cout << "\n3.Widget (varianta: "
#ifdef ATRIBUIRE_NAIVA
              << "delete apoi copiere"
#else
              << "copiere apoi delete"
#endif
              << ")\n";
    {
        Widget w("D");
        Widget* px = &w;
        Widget* py = &w;
        std::cout << "-- w = w;\n";
        w = w;
        w.print();
        std::cout << "-- *px = *py;\n";
        *px = *py;
        w.print();
        std::cout << "-- sfarsit bloc\n";
    }

    std::cout << "\n===== ITEM 12: copierea tuturor partilor unui obiect =====\n";

    std::cout << "\n4.PriorityCustomer ("
#ifdef UITA_BAZA
              << "partea Customer uitata"
#else
              << "partea Customer copiata"
#endif
              << ")\n";
    PriorityCustomer a("Ion", 1);
    PriorityCustomer b("Maria", 5);
    std::cout << "-- PriorityCustomer c(a);\n";
    PriorityCustomer c(a);
    c.print();
    std::cout << "-- b = a;\n";
    b = a;
    b.print();

    std::cout << "\nSfarsit main\n";
}
