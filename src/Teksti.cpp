#include "Teksti.h"

std::string shkurto(const std::string& teksti) {
    const char* hapesirat = " \t\r\n";
    const auto fillimi = teksti.find_first_not_of(hapesirat);
    if (fillimi == std::string::npos) return "";
    const auto fundi = teksti.find_last_not_of(hapesirat);
    return teksti.substr(fillimi, fundi - fillimi + 1);
}

std::string neTeVogla(std::string teksti) {
    for (char& c : teksti) {
        if (c >= 'A' && c <= 'Z') c = static_cast<char>(c - 'A' + 'a');
    }
    return teksti;
}
