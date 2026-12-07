#include <tema3/unitati.hpp>
#include <iomanip>
#include <sstream>

namespace geometrie {

std::string cuDouaZecimale(double valoare) {
    std::ostringstream os;
    os << std::fixed << std::setprecision(2) << valoare;
    return os.str();
}

namespace metric {
    std::string formateaza(double lungimeCm) {
        return cuDouaZecimale(lungimeCm) + " cm";
    }
}

namespace imperial {
    std::string formateaza(double lungimeCm) {
        return cuDouaZecimale(lungimeCm / 2.54) + " in";
    }
}

}
