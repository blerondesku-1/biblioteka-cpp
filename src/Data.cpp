#include "Data.h"

#include <ctime>
#include <iomanip>
#include <sstream>

namespace {

bool vitIBrishte(int viti) {
    return (viti % 4 == 0 && viti % 100 != 0) || viti % 400 == 0;
}

int ditetEVitit(int viti) { return vitIBrishte(viti) ? 366 : 365; }

int ditetEMuajit(int viti, int muaji) {
    const int ditet[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    return muaji == 2 && vitIBrishte(viti) ? 29 : ditet[muaji - 1];
}

}  // namespace

int neDite(int viti, int muaji, int dita) {
    int shuma = dita - 1;
    for (int v = 1970; v < viti; ++v) shuma += ditetEVitit(v);
    for (int m = 1; m < muaji; ++m) shuma += ditetEMuajit(viti, m);
    return shuma;
}

int ditaSot() {
    const std::time_t tani = std::time(nullptr);
    const std::tm* koha = std::localtime(&tani);
    return neDite(koha->tm_year + 1900, koha->tm_mon + 1, koha->tm_mday);
}

std::string dataNeTekst(int dite) {
    int viti = 1970;
    while (dite >= ditetEVitit(viti)) dite -= ditetEVitit(viti++);
    int muaji = 1;
    while (dite >= ditetEMuajit(viti, muaji)) dite -= ditetEMuajit(viti, muaji++);

    std::ostringstream dalja;
    dalja << std::setfill('0') << std::setw(2) << dite + 1 << '.' << std::setw(2) << muaji << '.'
          << viti;
    return dalja.str();
}
