#include <tema3/punct.hpp>
#include <tema3/unitati.hpp>
#include <tema3/iforma.hpp>
#include <tema3/iscalabil.hpp>
#include <tema3/forma.hpp>
#include <tema3/cerc.hpp>
#include <tema3/poligon.hpp>
#include <iostream>
#include <memory>
#include <string>
#include <utility>
#include <vector>

static const char* daNu(bool b) { return b ? "da" : "nu"; }

static geometrie::Poligon creeazaPatrat(const std::string& eticheta, double latura) {
    return geometrie::Poligon(eticheta, {{0, 0}, {latura, 0}, {latura, latura}, {0, latura}});
}

// primeste orice forma prin referinta la interfata
static void raport(const geometrie::IForma& f) {
    std::cout << "  " << f.nume() << ": arie = " << geometrie::cuDouaZecimale(f.arie())
              << ", perimetru = " << geometrie::metric::formateaza(f.perimetru()) << '\n';
}

static void demoPunct() {
    using geometrie::Punct;
    Punct a(1, 2);
    Punct b(3, 4);
    std::cout << "a = " << a << ", b = " << b << '\n';
    std::cout << "a + b  = " << (a + b) << "   a.operator+(b)\n";
    std::cout << "a - b  = " << (a - b) << '\n';
    std::cout << "-a     = " << (-a) << "   operator unar\n";
    std::cout << "a * 3  = " << (a * 3) << "   membru: a.operator*(3)\n";
    std::cout << "3 * a  = " << (3 * a) << "   friend: operator*(3, a)\n";
    a += b;
    std::cout << "a += b => a = " << a << '\n';
    std::cout << "a == b: " << daNu(a == b) << ", a != b: " << daNu(a != b) << '\n';
}

static void demoOperatoriPoligon() {
    geometrie::Poligon t("T", {{0, 0}, {4, 0}, {0, 3}});
    std::cout << t << '\n';
    std::cout << "t[1] = " << t[1] << '\n';
    t[1] = t[1] + geometrie::Punct(2, 0);   // operator[] intoarce o referinta
    std::cout << "dupa t[1] = t[1] + (2, 0): " << t << '\n';
    t += geometrie::Punct(6, 3);
    std::cout << "dupa t += (6, 3):          " << t << '\n';
    std::cout << "-- sfarsit functie\n";
}

static void demoAtribuireCopiere() {
    geometrie::Poligon p1("P1", {{0, 0}, {2, 0}, {1, 2}});
    geometrie::Poligon p2("P2");
    std::cout << "-- p2 = p1;\n";
    p2 = p1;
    std::cout << "-- p1[0] = (9, 9);\n";
    p1[0] = geometrie::Punct(9, 9);
    std::cout << "p1: " << p1 << '\n';
    std::cout << "p2: " << p2 << "   (copie separata)\n";
    std::cout << "p1 == p2: " << daNu(p1 == p2) << '\n';

    geometrie::Poligon p3("P3");
    std::cout << "-- p3 = p2 = p1;   (atribuire in lant)\n";
    p3 = p2 = p1;
    std::cout << "p3: " << p3 << '\n';
    std::cout << "-- sfarsit functie\n";
}

static void demoAtribuireMutare() {
    geometrie::Poligon p1("P1", {{0, 0}, {2, 0}, {1, 2}});
    geometrie::Poligon p2("P2", {{5, 5}, {6, 5}, {6, 6}, {5, 6}});
    std::cout << "-- p2 = std::move(p1);\n";
    p2 = std::move(p1);
    std::cout << "p1 are " << p1.numarVarfuri() << " varfuri\n";
    std::cout << "p2: " << p2 << '\n';

    std::cout << "-- p1 = creeazaPatrat(\"Q\", 2);   (din obiect temporar)\n";
    p1 = creeazaPatrat("Q", 2);
    std::cout << "p1: " << p1 << '\n';
    std::cout << "-- sfarsit functie\n";
}

int main() {
    std::cout << "\n===== ITEM 1: supraincarcarea operatorilor =====\n";

    std::cout << "\n1.Punct: operatori membri si friend\n";
    demoPunct();

    std::cout << "\n2.Poligon: operator[], operator+=, operator<<\n";
    demoOperatoriPoligon();

    std::cout << "\n3.Poligon: copy assignment (copiere profunda)\n";
    demoAtribuireCopiere();

    std::cout << "\n4.Poligon: move assignment (preia vectorul de varfuri)\n";
    demoAtribuireMutare();

    std::cout << "\n===== ITEM 2: mostenire, functii virtuale, pur virtuale, interfete =====\n";

    std::cout << "\n5.Ierarhia: IForma, IScalabil (interfete) -> Forma (abstracta) -> Cerc, Poligon\n";
    geometrie::Cerc c("C", geometrie::Punct(0, 0), 1.0);
    geometrie::Poligon d("D", {{0, 0}, {4, 0}, {4, 2}, {0, 2}});
    geometrie::IForma* pi = &c;   // pointer la clasa abstracta: permis
    std::cout << "IForma* pi = &c;  pi->nume() = " << pi->nume() << '\n';

    std::cout << "\n6.Polimorfism: vector<unique_ptr<IForma>>\n";
    {
        std::vector<std::unique_ptr<geometrie::IForma>> forme;
        forme.push_back(std::make_unique<geometrie::Cerc>("C1", geometrie::Punct(1, 1), 2.0));
        forme.push_back(std::make_unique<geometrie::Poligon>(
            "T1", std::initializer_list<geometrie::Punct>{{0, 0}, {3, 0}, {0, 4}}));
        for (const auto& forma : forme) {
            raport(*forma);
        }
        std::cout << "-- sfarsit bloc: destructorul virtual elibereaza corect\n";
    }

    std::cout << "\n7.descrie(): virtuala, cu implementare in Forma\n";
    const geometrie::Forma* forme[] = {&c, &d};
    for (const geometrie::Forma* forma : forme) {
        std::cout << "-- forma->descrie();   (" << forma->nume() << ")\n";
        forma->descrie();
    }

    std::cout << "\n8.Interfata IScalabil: scaleaza(2)\n";
    geometrie::IScalabil* scalabile[] = {&c, &d};
    for (geometrie::IScalabil* s : scalabile) {
        s->scaleaza(2);
    }
    raport(c);
    raport(d);

    std::cout << "\n===== ITEM 3: namespaces =====\n";

    std::cout << "\n9.Nume complet calificat\n";
    geometrie::Punct a(0, 0);
    geometrie::Punct b(3, 4);
    std::cout << "geometrie::distanta(a, b)          = " << geometrie::distanta(a, b) << '\n';
    std::cout << "geometrie::metric::formateaza(10)  = " << geometrie::metric::formateaza(10) << '\n';

    std::cout << "\n10.Declaratie using: un singur nume\n";
    {
        using geometrie::imperial::formateaza;
        std::cout << "formateaza(10) = " << formateaza(10) << '\n';
    }

    std::cout << "\n11.Directiva using namespace: toate numele\n";
    {
        using namespace geometrie::metric;
        std::cout << "formateaza(10) = " << formateaza(10) << "   (geometrie::metric)\n";
    }
    {
        using namespace geometrie::imperial;
        std::cout << "formateaza(10) = " << formateaza(10) << "   (geometrie::imperial)\n";
    }

    std::cout << "\nSfarsit main: destructori\n";
}
