#include <stdexcept>

#include "Data.h"
#include "Huazimet.h"
#include "testim.h"

int main() {
    KONTROLLO(neDite(1970, 1, 1) == 0);
    KONTROLLO(neDite(2000, 3, 1) == 11017);
    KONTROLLO(dataNeTekst(neDite(2024, 2, 29)) == "29.02.2024");
    KONTROLLO(dataNeTekst(neDite(2025, 12, 31) + 1) == "01.01.2026");

    Katalogu katalogu;
    RegjistriAnetareve anetaret;
    SherbimiHuazimeve sherbimi(katalogu, anetaret);
    const int libri = katalogu.shto("Libri A", "Autori A", 2001, 4);
    const int ana = anetaret.shto("Ana Test", "ana@example.com");
    const int bora = anetaret.shto("Bora Test", "bora@example.com");

    const int i1 = sherbimi.huazo(libri, ana, 100);
    const int i2 = sherbimi.huazo(libri, ana, 100);
    sherbimi.huazo(libri, ana, 100);
    KONTROLLO_GABIM(sherbimi.huazo(libri, ana, 100), std::logic_error);  // kufiri 3
    KONTROLLO(katalogu.gjej(libri)->teLira == 1);

    sherbimi.huazo(libri, bora, 110);
    KONTROLLO_GABIM(sherbimi.huazo(libri, bora, 110), std::logic_error);  // pa kopje
    KONTROLLO_GABIM(sherbimi.huazo(libri, 99, 110), std::invalid_argument);

    KONTROLLO(sherbimi.meVonese(114).empty());
    KONTROLLO(sherbimi.meVonese(115).size() == 3);

    KONTROLLO(sherbimi.kthe(i1, 114) == 0);
    KONTROLLO(sherbimi.kthe(i2, 117) == 3 * SherbimiHuazimeve::GJOBA_CENT_PER_DITE);
    KONTROLLO_GABIM(sherbimi.kthe(i1, 118), std::logic_error);
    KONTROLLO(sherbimi.aktive().size() == 2);
    KONTROLLO_GABIM(sherbimi.fshiAnetarin(ana), std::logic_error);

    return perfundo();
}
