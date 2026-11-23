#include <lucrare6/investment.hpp>
#include <lucrare6/mutex.hpp>
#include <lucrare6/lock.hpp>
#include <lucrare6/lock_partajat.hpp>
#include <iostream>
#include <memory>
#include <stdexcept>

static void fManual(bool iesireRapida) {
    Investment* pInv = createInvestment(iesireRapida ? "manual-return" : "manual");
    pInv->print();
    if (iesireRapida) return;
    delete pInv;
}

static void fRaii(bool arunca) {
    std::unique_ptr<Investment> pInv(createInvestment("raii"));
    pInv->print();
    if (arunca) throw std::runtime_error("eroare in fRaii");
}

int main() {
    std::cout << "\n===== ITEM 13: obiecte care gestioneaza resurse =====\n";

    std::cout << "\n1.delete manual\n";
    std::cout << "-- fManual(false);\n";
    fManual(false);
    std::cout << "-- fManual(true);  (return inainte de delete)\n";
    fManual(true);

    std::cout << "\n2.unique_ptr: destructorul elibereaza resursa\n";
    std::cout << "-- fRaii(true);\n";
    try {
        fRaii(true);
    } catch (const std::exception& e) {
        std::cout << "exceptie prinsa: " << e.what() << '\n';
    }

    std::cout << "\n3.unique_ptr: un singur proprietar\n";
    {
        std::unique_ptr<Investment> p1(createInvestment("unic"));
        std::cout << "-- auto p2 = std::move(p1);\n";
        std::unique_ptr<Investment> p2 = std::move(p1);
        std::cout << "p1 " << (p1 ? "detine" : "e null") << ", p2 "
                  << (p2 ? "detine" : "e null") << '\n';
        std::cout << "-- sfarsit bloc\n";
    }

    std::cout << "\n4.shared_ptr: proprietari multipli\n";
    {
        std::shared_ptr<Investment> s1(createInvestment("partajat"));
        {
            std::shared_ptr<Investment> s2 = s1;
            std::cout << "use_count = " << s1.use_count() << '\n';
        }
        std::cout << "use_count = " << s1.use_count() << '\n';
        std::cout << "-- sfarsit bloc\n";
    }

    std::cout << "\n===== ITEM 14: copierea in clasele care gestioneaza resurse =====\n";

    Mutex m{"m"};

    std::cout << "\n5.Lock: RAII pentru un mutex\n";
    {
        Lock ml(&m);
        std::cout << "  sectiune critica\n";
    }

    std::cout << "\n6.Copierea unui Lock ("
#ifdef COPIERE_IMPLICITA
              << "copiere generata de compilator"
#else
              << "copiere interzisa"
#endif
              << ")\n";
    {
        Lock ml1(&m);
#if defined(COPIERE_IMPLICITA) || defined(INCEARCA_COPIERE)
        Lock ml2(ml1);
#endif
        std::cout << "-- sfarsit bloc\n";
    }

    std::cout << "\n7.LockPartajat: numararea referintelor\n";
    {
        LockPartajat l1(&m);
        {
            LockPartajat l2(l1);
            std::cout << "proprietari = " << l1.numarProprietari() << '\n';
        }
        std::cout << "proprietari = " << l1.numarProprietari() << '\n';
        std::cout << "-- sfarsit bloc\n";
    }

    std::cout << "\nSfarsit main\n";
}
