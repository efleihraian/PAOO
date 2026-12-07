#pragma once
#include <string>

namespace geometrie {

std::string cuDouaZecimale(double valoare);

// namespace-uri imbricate: acelasi nume de functie, fara conflict
namespace metric {
    std::string formateaza(double lungimeCm);
}

namespace imperial {
    std::string formateaza(double lungimeCm);
}

}
