#include <tema3/forma.hpp>
#include <tema3/unitati.hpp>
#include <iostream>

namespace geometrie {

Forma::Forma(const std::string& eticheta) : eticheta_(eticheta) {}

void Forma::descrie() const {
    // nume(), arie(), perimetru() sunt virtuale: se apeleaza versiunea din clasa derivata
    std::cout << "  [Forma::descrie] " << nume() << " '" << eticheta_
              << "': arie = " << cuDouaZecimale(arie())
              << ", perimetru = " << metric::formateaza(perimetru()) << '\n';
}

}
